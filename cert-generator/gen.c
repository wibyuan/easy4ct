/*
 * gen.c —— 生成器 v2：分支定界搜索（条件细分 + 可约 R 叶 + 毂盖 H 叶）
 *
 * 契约（重申，全部遵守）：
 *   - 从 Ω_d 出发，用 [D] 允许的数学（axle/条件细分/毂盖 (H1)(H2)/骨架可约）
 *     构造断言树（呈现）；绝不引入原树数据（无压缩/硬编码/位点表）；
 *   - 候选呈现 → 对抗器验收：verify_rv（逐字节语义壳）与 RSST 原版 discharge
 *     双验收，通过 → FOUND；两者之一失败 → 该候选作废并取错误行号线索；
 *   - 对已知成立的清单（633 构型 + rules + 度数 d），搜索耗尽代表策略不完备，
 *     如实输出 NOT_FOUND（不冒充 IMPOSSIBLE；IMPOSSIBLE 只在数学上不成立时才使用）。
 *
 * 数学子程序是对照 cert-verifier/rv_discharge.c（= discharge.c 逐字节语义）
 * 的等价实现：GetQuestion/Getadjmat/DoFan/GetEdgelist/RootedSubConf/SubConf
 * 与骨架/良置判定逐一对应，不凭记忆发明逻辑。
 *
 * 构建: gcc -std=c17 -O2 -Wall -Wextra -Werror gen.c -o gen
 * 运行: cd rsst/code && /abs/gen <d|all> </abs/verify_rv> </abs/discharge> [canddir]
 *       （外部路径必须为绝对路径；验证器从 cwd 读 rules/unavoidable.conf）
 */
#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define D_MIN 7
#define D_MAX 11
#define DEPTH_MAX 9              /* 细分深度上限（present11 最深 L9，超过必无解） */
#define ADJ_MAX 64               /* 轴数组尺寸（rv CARTVERT=5*MAXVAL+2=62） */
#define RM 27                    /* 构型矩阵行数（0..26） */
#define RM_D 13                  /* 矩阵列数（邻接表 0..12） */
#define CONF_MAX 640             /* unavoidable.conf 构型上限（源程序 CONFS） */
#define Q_MAX 30                 /* 提问长度上限 */
#define MAXOUTLETS 110
#define INFTY 12

/* ── 轴 ── */
typedef struct { int low[ADJ_MAX], upp[ADJ_MAX]; } axle;

static void axle_init(axle *A, int d)
{
    A->low[0] = A->upp[0] = d;
    for (int i = 1; i <= 5 * d; i++) {
        A->low[i] = 5;
        A->upp[i] = INFTY;
    }
}

/* ── 构型与提问（对照 rv ReadConf/GetQuestion）── */
typedef struct { int u, v, z, xi; } query;

static int confmat[CONF_MAX][RM][RM_D];
static query questions[CONF_MAX][Q_MAX];
static int nconf = 0;

/* 读入 unavoidable.conf（逐构型；坐标区跳过），等价 rv ReadConf 的解析步序 */
static int load_confs(const char *fname)
{
    FILE *F = fopen(fname, "r");
    if (!F) { fprintf(stderr, "Unable to open %s\n", fname); return -1; }
    char S[512], *t, name[512];
    for (nconf = 0; !feof(F) && nconf < CONF_MAX; ) {
        name[0] = '\0';
        t = name;
        while (*t == '\0' || *t == '\n') {
            if (fgets(name, sizeof(name), F) == NULL) goto done;
            for (t = name; *t == ' ' || *t == '\t'; t++)
                ;
        }
        if (fgets(S, sizeof(S), F) == NULL) break;
        int n, r, a02, a03;
        if (sscanf(S, "%d%d%d%d", &n, &r, &a02, &a03) != 4) {
            fprintf(stderr, "Bad header in %s\n", name); fclose(F); return -1;
        }
        if (n >= RM) { fprintf(stderr, "Too many vertices %d\n", n); fclose(F); return -1; }
        if (fgets(S, sizeof(S), F) == NULL) break;       /* contract 行 */
        int (*A)[RM_D] = confmat[nconf];
        A[0][0] = n; A[0][1] = r;
        for (int i = 1; i <= n; i++) {
            if (fgets(S, sizeof(S), F) == NULL) { fclose(F); return -1; }
            int j, deg;
            if (sscanf(S, "%d%d", &j, &deg) != 2 || i != j) {
                fprintf(stderr, "Bad adjacency row %d in %s\n", i, name);
                fclose(F); return -1;
            }
            if (deg >= RM_D) { fprintf(stderr, "Degree %d too big\n", deg); fclose(F); return -1; }
            A[i][0] = deg;
            for (t = S; *t < '0' || *t > '9'; t++)
                ;
            for (; *t >= '0' && *t <= '9'; t++)
                ;
            for (; *t < '0' || *t > '9'; t++)
                ;
            for (; *t >= '0' && *t <= '9'; t++)
                ;
            for (j = 1; j <= deg; j++) {
                if (sscanf(t, "%d", &A[i][j]) != 1) {
                    fprintf(stderr, "Bad neighbour %d of %d in %s\n", j, i, name);
                    fclose(F); return -1;
                }
                for (; *t < '0' || *t > '9'; t++)
                    ;
                for (; *t >= '0' && *t <= '9'; t++)
                    ;
            }
        }
        /* 坐标区：仿 rv ReadConf 逐行收集直到覆盖 n 个坐标 */
        for (int i = 1; i <= n; ) {
            if (fgets(S, sizeof(S), F) == NULL) break;
            int tmp[8];
            int k = sscanf(S, "%d%d%d%d%d%d%d%d",
                           &tmp[0], &tmp[1], &tmp[2], &tmp[3],
                           &tmp[4], &tmp[5], &tmp[6], &tmp[7]);
            if (k == 0) { fprintf(stderr, "Bad coordinates of %s\n", name); fclose(F); return -1; }
            i += k;
        }
        (void) (fgets(S, sizeof(S), F) == NULL);      /* 分隔空行 */
        nconf++;
    }
done:
    fclose(F);
    return nconf;
}

/* GetQuestion：顶点序列向提问序列的展开（对照 rv L1641-1732） */
static void make_question(int (*A)[RM_D], query *Q)
{
    int nverts = Q[1].u = A[0][0];
    int ring = Q[1].v = A[0][1];
    int u = 0;
    int found[RM];
    for (int v = 0; v <= nverts; v++) found[v] = 0;
    int max = 0, best = 0, secondbest = 0;
    for (int v = ring + 1; v <= nverts; v++)
        if (A[v][0] > max) { max = A[v][0]; best = v; }
    Q[0].z = best; Q[0].xi = A[best][0]; found[best] = 1;
    max = 0;
    for (int i = 1; i <= A[best][0]; i++) {
        int v = A[best][i];
        if (v <= ring) continue;
        if (A[v][0] > max) { max = A[v][0]; secondbest = v; }
    }
    Q[1].z = secondbest; Q[1].xi = A[secondbest][0]; found[secondbest] = 1;
    int nfound = 2;
    for (int search = 0; search < nfound; search++) {
        int v = Q[search].z;
        if (v <= ring) continue;
        int d = A[v][0], i = 1, h;
        for (; !found[A[v][i]]; i++)
            ;
        for (h = (i == 1) ? d : i - 1; h != i; h = (h == 1) ? d : h - 1) {
            u = A[v][h];
            if (u <= ring) break;
            if (found[u]) continue;
            Q[nfound].z = u;
            Q[nfound].xi = u > ring ? A[u][0] : 0;
            Q[nfound].u = A[v][(h == d) ? 1 : h + 1];
            Q[nfound].v = v;
            nfound++; found[u] = 1;
        }
        if (h == i) continue;
        int j;
        for (j = (i == d) ? 1 : i + 1; ; j = (j == d) ? 1 : j + 1) {
            int w = A[v][j];
            if (w <= ring) break;
            if (found[w]) continue;
            Q[nfound].z = w;
            Q[nfound].xi = w > ring ? A[w][0] : 0;
            Q[nfound].u = v;
            Q[nfound].v = A[v][(j == 1) ? d : j - 1];
            nfound++; found[w] = 1;
        }
        int r = (h >= j) ? h - j : h - j + d;
        if (r <= 2) continue;
        Q[nfound].z = u;
        Q[nfound].xi = u > ring ? A[u][0] : 0;
        Q[nfound].u = A[v][(h == d) ? 1 : h + 1];
        Q[nfound].v = v;
        nfound++;
        for (int g = (h == 1) ? d : h - 1; g != j; g = (g == 1) ? d : g - 1) {
            int t = A[v][g];
            if (t <= ring || found[t]) { fprintf(stderr, "Error in make_question\n"); exit(1); }
            Q[nfound].z = t;
            Q[nfound].xi = t > ring ? A[t][0] : 0;
            Q[nfound].u = Q[nfound - 1].z;
            Q[nfound].v = v;
            nfound++; found[t] = 1;
        }
    }
    Q[nfound].u = -1;               /* 结束标记 */
}

/* ── 骨架三角形表与边表（对照 rv Getadjmat/DoFan/GetEdgelist/AddToList）── */
static int adjmat[ADJ_MAX][ADJ_MAX];
static int edgelist[12][9][134];

static void DoFan(int deg, int i, int k, int m[ADJ_MAX][ADJ_MAX])
{
    int a = i == 1 ? 2 * deg : deg + i - 1;
    int b = deg + i;
    int c, d, e;
    if (k == 5) {
        m[i][a] = b; m[a][b] = i; m[b][i] = a;
        return;
    }
    c = 2 * deg + i;
    m[i][a] = c; m[a][c] = i; m[c][i] = a;
    if (k == 6) {
        m[i][c] = b; m[c][b] = i; m[b][i] = c;
        return;
    }
    d = 3 * deg + i;
    m[i][c] = d; m[c][d] = i; m[d][i] = c;
    if (k == 7) {
        m[i][d] = b; m[d][b] = i; m[b][i] = d;
        return;
    }
    e = 4 * deg + i;
    m[i][d] = e; m[d][e] = i; m[e][i] = d;
    m[i][e] = b; m[e][b] = i; m[b][i] = e;
}

static void Getadjmat(const axle *A, int m[ADJ_MAX][ADJ_MAX])
{
    int deg = A->low[0];
    for (int a = 0; a < 5 * deg + 2; a++)
        for (int b = 0; b < 5 * deg + 2; b++)
            m[a][b] = -1;
    for (int i = 1; i <= deg; i++) {
        int h = (i == 1) ? deg : i - 1;
        m[0][h] = i; m[i][0] = h; m[h][i] = 0;
        int a = deg + h;
        m[i][h] = a; m[a][i] = h; m[h][a] = i;
        if (A->upp[i] < 9)
            DoFan(deg, i, A->upp[i], m);
    }
}

static void AddToList(int e[12][9][134], int u, int v, const int *degree)
{
    int a = degree[u], b = degree[v];
    if ((a >= b) && (b <= 8) && (a <= 11) && ((a <= 8) || (u == 0))) {
        int *q = e[a][b];
        if (q[0] + 2 >= 134) { fprintf(stderr, "More than 134 entries in edgelist\n"); exit(39); }
        q[++q[0]] = u; q[++q[0]] = v;
    }
    if ((b >= a) && (a <= 8) && (b <= 11) && ((b <= 8) || (v == 0))) {
        int *q = e[b][a];
        if (q[0] + 2 >= 134) { fprintf(stderr, "More than 134 entries in edgelist\n"); exit(41); }
        q[++q[0]] = v; q[++q[0]] = u;
    }
}

static void GetEdgelist(const axle *A, int e[12][9][134])
{
    int deg = A->upp[0];
    for (int a = 5; a <= 11; a++)
        for (int b = 5; b <= 8 && b <= a; b++)
            e[a][b][0] = 0;
    for (int i = 1; i <= deg; i++) {
        AddToList(e, 0, i, A->upp);
        int h = (i == 1) ? deg : i - 1;
        AddToList(e, i, h, A->upp);
        int a = deg + h, b = deg + i;
        AddToList(e, i, a, A->upp);
        AddToList(e, i, b, A->upp);
        if (A->low[i] != A->upp[i]) continue;
        if (A->upp[i] == 5) { AddToList(e, a, b, A->upp); continue; }
        int c = 2 * deg + i;
        AddToList(e, a, c, A->upp);
        AddToList(e, i, c, A->upp);
        if (A->upp[i] == 6) { AddToList(e, b, c, A->upp); continue; }
        int d = 3 * deg + i;
        AddToList(e, c, d, A->upp);
        AddToList(e, i, d, A->upp);
        if (A->upp[i] == 7) { AddToList(e, b, d, A->upp); continue; }
        if (A->upp[i] != 8) { fprintf(stderr, "Unexpected error in GetEdgelist\n"); exit(36); }
        int k = 4 * deg + i;
        AddToList(e, d, k, A->upp);
        AddToList(e, i, k, A->upp);
        AddToList(e, b, k, A->upp);
    }
}

/* 良置诱导子配置测试：对照 rv RootedSubConf */
static int RootedSubConf(const int *degree, int m[ADJ_MAX][ADJ_MAX],
                         const query *question, int *image,
                         int x, int y, int clockwise)
{
    int deg = degree[0];
    static int used[ADJ_MAX];
    for (int j = 0; j < ADJ_MAX; j++) { used[j] = 0; image[j] = -1; }
    image[0] = clockwise;
    image[question[0].z] = x;
    image[question[1].z] = y;
    used[x] = 1; used[y] = 1;
    for (const query *Q = question + 2; Q->u >= 0; Q++) {
        int w = clockwise
            ? m[image[Q->u]][image[Q->v]]
            : m[image[Q->v]][image[Q->u]];
        if (w == -1) return 0;
        if (Q->xi && Q->xi != degree[w]) return 0;
        if (used[w]) return 0;
        image[Q->z] = w;
        used[w] = 1;
    }
    /* 良置：每个不在像中的轮辐 v，帽 v±1 至少一个不在像中 */
    for (int j = 1; j <= deg; j++)
        if (!used[j] && used[deg + j] && used[(j == 1) ? 2 * deg : deg + j - 1])
            return 0;
    return 1;
}

static int SubConf(int m[ADJ_MAX][ADJ_MAX], const int *degree,
                   const query *question, int e[12][9][134], int *image)
{
    int *pedge = e[question[0].xi][question[1].xi];
    for (int i = 1; i <= pedge[0]; i++) {
        int x = pedge[i++];
        int y = pedge[i];
        if (RootedSubConf(degree, m, question, image, x, y, 1) ||
            RootedSubConf(degree, m, question, image, x, y, 0))
            return 1;
    }
    return 0;
}

/* 半可约判定：某好配置是骨架的良置诱导子配置（对照 rv Reduce 的 SubConf 调用）。
 * 找到则输出 h（构型序号）与 image（映射表）。 */
static bool find_good(const axle *A, int *hout, int *image)
{
    Getadjmat(A, adjmat);
    GetEdgelist(A, edgelist);
    for (int h = 0; h < nconf; h++)
        if (SubConf(adjmat, A->upp, questions[h], edgelist, image)) { *hout = h;
            if (getenv("GEN_DBG"))
                fprintf(stderr, "FG: found conf %d (d=%d n=%d r=%d)\n", h, A->low[0], questions[h][1].u, questions[h][1].v);
            return true;
        }
    if (getenv("GEN_DBG"))
        fprintf(stderr, "FG: no config found (d=%d)\n", A->low[0]);
    return false;
}

/* 可约判据：r 行（Reducibility disposition）的完整语义 = 对抗器 Reduce 的
 * "半可约压栈遍历"（对照 rv Reduce：栈上每轴半可约，否则非可约；
 * 栈上限 MAXASTACK=5，超限则原程序报错，生成器不写出此类候选）。 */
static bool reducible_walk(const axle *A)
{
    axle st[6];
    int top, i, h, v;
    static int image[ADJ_MAX];
    st[0] = *A;
    for (top = 1; top > 0; ) {
        axle B = st[--top];
        if (!find_good(&B, &h, image))
            return false;
        int verts = questions[h][1].u;   /* 自由补全顶点数（rv 用 redverts） */
        int ring = questions[h][1].v;
        for (i = ring + 1; i <= verts; i++) {
            v = image[i];
            if (B.low[v] == B.upp[v])
                continue;
            if (top >= 5)
                return false;            /* 超出对抗器 MAXASTACK */
            st[top] = B;
            st[top].upp[v] = B.upp[v] - 1;
            top++;
        }
    }
    return true;
}

/* ── 呈现行序列 ── */
enum { K_C = 0, K_R, K_H, K_S };
typedef struct {
    int lvl;
    int kind;
    int n, m;                 /* K_C */
    int x[12], y[12], v[12], ntri;   /* K_H */
    int sk, se, sl, sm;       /* K_S：k, ε, 源行 level/line */
    int pad;
} pline;

typedef struct {
    pline ln[1024];
    int cnt;
} pseq;

static void seq_add(pseq *s, pline l) { s->ln[s->cnt++] = l; }

/* 序列化为 present 文件（verifier 从 cwd 读 rules/unavoidable.conf） */
static void write_present(const char *path, int d, const pseq *s)
{
    FILE *f = fopen(path, "w");
    if (!f) { perror("write"); exit(2); }
    fprintf(f, "Degree %d\n", d);
    for (int i = 0; i < s->cnt; i++) {
        const pline *l = &s->ln[i];
        switch (l->kind) {
        case K_C:
            fprintf(f, "L%d C %d %d \n", l->lvl, l->n, l->m);
            break;
        case K_R:
            fprintf(f, "L%d R\n", l->lvl);
            break;
        case K_H: {
            fprintf(f, "L%d H ", l->lvl);
            for (int j = 0; j < l->ntri; j++)
                fprintf(f, "(%d,%d,%d) ", l->x[j], l->y[j], l->v[j]);
            fprintf(f, "\n");
            break;
        }
        case K_S:
            fprintf(f, "L%d S %d %d %d %d\n", l->lvl, l->sk, l->se, l->sl, l->sm);
            break;
        }
    }
    fprintf(f, "Q.E.D.\n");
    fclose(f);
}

/* ── 条件细分：A∧c 与 A∧¬c（对照 rv CheckCondition 的轴更新；调用前须兼容）── */
static axle apply_c(const axle *A, int n, int m)
{
    axle B = *A;
    if (m > 0) B.low[n] = m; else B.upp[n] = -m;
    return B;
}
static axle apply_neg(const axle *A, int n, int m)
{
    axle B = *A;
    if (m > 0) B.upp[n] = m - 1; else B.low[n] = 1 - m;
    return B;
}

/* 启发式选首要点。策略先验（对 present11 的行分析）：C 行全为下界分支
 * （m>0，逐步 m=8,7,6…），轮辐按序推进；负 m（上界分支）未被使用。
 * 轴值域 5..8（9..12 不可细分）。返回 (i, m) 使分支轴 low[i]=m。
 * pick_next：同层链的第 used+1 次细分——全序 (i,t) 上严格大于上次的
 * 第一个可行组合（保证回溯/链式推进不重不漏）。 */
static bool pick_next(const axle *A, int last_n, int last_t, int *pn, int *pt)
{
    int d = A->low[0];
    for (int i = 1; i <= d; i++) {
        int tlo = (i == last_n && last_t) ? last_t + 1 : 6;
        for (int t = 8; t >= tlo; t--) {
            if (t > 8 || t < 6) continue;
            int lo = A->low[i], up = A->upp[i];
            if (lo < t && t <= up) { *pn = i; *pt = t; return true; }
        }
    }
    for (int i = 1; i <= d; i++) {     /* 帽位置（次选） */
        int n = d + i;
        int tlo = (n == last_n && last_t) ? last_t + 1 : 6;
        for (int t = 8; t >= tlo; t--) {
            if (t > 8 || t < 6) continue;
            int lo = A->low[n], up = A->upp[n];
            if (lo < t && t <= up) { *pn = n; *pt = t; return true; }
        }
    }
    return false;
}

/* ── 本地毂盖验证数学（对照 rv ReadOutlets/DoOutlet/OutletForced/OutletPermitted/CheckBound；
 * 本地先筛，候选毂盖由对抗器双验收最终裁决）── */
typedef struct { int number, nolines, value, pos[17], low[17], upp[17]; } outlet;
typedef struct { const outlet *T; int x; } posout;

#define MAXOUT 110
static int nouts = 0;
static outlet outlets[MAXOUT];

typedef struct { int x[12], y[12], v[12], ntri; } hubcap;

/* DoOutlet：对照 rv（含 U/V 三角形展开、b 编码拆解、(T2)(T3) 检查） */
static bool DoOutlet_local(int d, int number, const int X[], const int Y[],
                           const int z[], const int b[], outlet *T)
{
    int phi[17];
    int m[ADJ_MAX][ADJ_MAX];
    axle Z;
    axle_init(&Z, d);
    Getadjmat(&Z, m);
    T->nolines = z[0] - 1;
    T->number = number;
    for (int i = 0; i < 17; i++) phi[i] = -1;
    if (number > 0) { phi[0] = 1; phi[1] = 0; T->value = 1; T->pos[0] = 1; }
    else { phi[0] = 0; phi[1] = 1; T->value = -1; T->pos[0] = 1; }
    int k = number > 0 ? 1 : 0;
    int i = 0, j = 0, u = 0, v = 0;
    for (; j < z[0]; i++, j++) {
        T->low[i] = b[j] / 10;
        T->upp[i] = b[j] % 10;
        if (T->upp[i] == 9) T->upp[i] = INFTY;
        if (T->low[i] == 0) T->low[i] = T->upp[i];
        if (T->low[i] > T->upp[i]) return false;
        if (T->low[i] < 5 || T->low[i] > 9 || T->upp[i] > INFTY || T->upp[i] == 9)
            return false;
        if (j == k) {
            if (T->low[k] > d || T->upp[k] < d)
                return false;            /* 出口不适用于本度数（对照 rv return 0） */
            i--;
            continue;
        }
        if (j >= 2) {
            u = phi[X[z[j]]];
            v = phi[Y[z[j]]];
            if (u < 0 || u > 5 * d || v < 0 || v > 5 * d) return false;
            T->pos[i] = phi[z[j]] = m[u][v];
        }
        u = T->pos[i];
        if (u <= 0 || u > 5 * d) return false;
        if (u <= d && T->low[i] == T->upp[i])
            DoFan(d, u, T->low[i], m);
    }
    return true;
}

/* ReadOutlets_local：读 rules 文件（对照 rv；'i' 行=上一规则镜像） */
static void load_outlets(int d)
{
    static int U[] = {0, 0, 0, 1, 0, 3, 2, 1, 4, 3, 8, 3, 0, 0, 5, 6, 15};
    static int V[] = {0, 0, 1, 0, 2, 0, 1, 3, 2, 5, 2, 9, 4, 12, 0, 1, 1};
    FILE *F = fopen("rules", "r");
    if (!F) { fprintf(stderr, "Unable to open rules\n"); exit(405); }
    char line[512], *ch, s[64];
    int z[17], b[17];
    int n = -1;
    for (nouts = 0; fgets(line, sizeof(line), F) != NULL; ) {
        for (ch = line; *ch == ' ' || *ch == '\t'; ch++)
            ;
        if (*ch == '#' || *ch == '\\' || *ch == '\n' || *ch == '\0') continue;
        int number;
        if (sscanf(line, "%d%s", &number, s) != 2) { fprintf(stderr, "rule read err\n"); exit(1); }
        if (*s == 'i') {
            if (n < 0) { fprintf(stderr, "illegal rule ref\n"); exit(1); }
            if (nouts >= MAXOUT - 2) { fprintf(stderr, "too many outlets\n"); exit(1); }
            if (DoOutlet_local(d, number, V, U, z, b, &outlets[nouts])) nouts++;
            if (DoOutlet_local(d, -number, V, U, z, b, &outlets[nouts])) nouts++;
        } else {
            if (sscanf(line, "%*d%d%d", &b[0], &b[1]) != 2) { fprintf(stderr, "rule read err\n"); exit(1); }
            if (fgets(line, sizeof(line), F) == NULL) { fprintf(stderr, "rule EOF\n"); exit(1); }
            n = 2;
            for (ch = line; *ch == ' ' || *ch == '\t'; ch++)
                ;
            for (; *ch != '\0' && *ch != '\n'; n++) {
                if (n > 16) { fprintf(stderr, "too many rule vertices\n"); exit(1); }
                if (sscanf(ch, "%d%d", z + n, b + n) != 2) { fprintf(stderr, "rule syntax\n"); exit(1); }
                if (z[n] < 0 || z[n] > 16) { fprintf(stderr, "illegal rule entry\n"); exit(1); }
                for (int k = 0; k < 2; k++) {
                    for (; *ch >= '0' && *ch <= '9'; ch++)
                        ;
                    for (; *ch == ' ' || *ch == '\t'; ch++)
                        ;
                }
            }
            z[0] = n;
            if (nouts >= MAXOUT - 2) { fprintf(stderr, "too many outlets\n"); exit(1); }
            if (DoOutlet_local(d, number, U, V, z, b, &outlets[nouts])) nouts++;
            if (DoOutlet_local(d, -number, U, V, z, b, &outlets[nouts])) nouts++;
        }
    }
    fclose(F);
    if (getenv("GEN_DUMP")) {
        for (int i = 0; i < nouts; i++) {
            fprintf(stderr, "%d  %d  %d\n", i, outlets[i].value, outlets[i].number);
            for (int j = 0; j < outlets[i].nolines; j++)
                fprintf(stderr, "%2d  %2d  %2d\n",
                        outlets[i].pos[j], outlets[i].low[j], outlets[i].upp[j]);
        }
    }
}

static int OutletForced_local(const axle *A, const outlet *T, int x)
{
    int d = A->low[0];
    x--;
    for (int i = 0; i < T->nolines; i++) {
        int p = T->pos[i];
        p = x + (p - 1) % d < d ? p + x : p + x - d;
        if (T->low[i] > A->low[p] || T->upp[i] < A->upp[p])
            return 0;
    }
    return T->value;
}

/* ReflForced：对照 rv（σ 反射映射：q = d-p+1 / 3d-p / 2d） */
static int ReflForced_local(const axle *A, const outlet *T, int x)
{
    int d = A->low[0];
    x--;
    for (int i = 0; i < T->nolines; i++) {
        int p = T->pos[i];
        p = x + (p - 1) % d < d ? p + x : p + x - d;
        int q;
        if (p < 1 || p > 2 * d)
            return 0;
        else if (p <= d)
            q = d - p + 1;
        else if (p < 2 * d)
            q = 3 * d - p;
        else
            q = 2 * d;
        if (T->low[i] > A->low[q] || T->upp[i] < A->upp[q])
            return 0;
    }
    return T->value;
}

/* ── 对称处置（S 叶）：历史 sym 候选（C 行产生的 fan-free 轴编码，对照
 * rv CheckCondition 的 "remember symmetry"），与当前轴的 τ^kσ^ε 强制关系
 * 判定（对照 rv CheckSymmetry）。候选栈的生命期：本层 search 返回时回退。 ── */
typedef struct {
    outlet T;
    int src_level;
    int src_line;
} sym_entry;

static sym_entry syms[4096];
static int nsyms = 0;
static int cond_n[DEPTH_MAX + 2], cond_m[DEPTH_MAX + 2];
/* cond_n/m：模拟 rv CheckCondition 的"每层一条条件"全局数组——
 * 检查用旧值（未赋值层为 0 → good=0，即各层首条 C 行不产生对称源），
 * 检查后赋本行、并把下一层置零（rv 结尾动作）。 */

/* （sym_dispose 已由 build_loop 内的 S 扫描游标取代——叶级在环需要
 * 逐候选 probe，而非一次取首命中。） */

/* （架构决定：毂盖 (H1) 判定（CheckBound 递归核算）由对抗器裁决并回传线索；
 *  生成器不再复刻该重判逻辑，避免两套同源实现的偏差风险。 ） */


/* ── 毂盖形态族（自对，纯算术 (H2) 预算筛选；(H1) 由对抗器裁决）。
 * 族表经消融实验裁剪：初版 16 形态中 12 个零命中（probe 全废），
 * 仅保留实测有命中的 4 形态——全部为"端点小值 + 中部大值"谱系
 * （含 RSST 两形态与搜索自发现的两个形态）。 ---- */
#define NFAM 4
static const int fam_v[NFAM][12] = {
    {2, 4, 5, 5, 5, 5, 5, 5, 5, 5, 4, 0},            /* Σ50，RSST 第一 H 形态，命中率22% */
    {4, 3, 4, 5, 5, 5, 5, 5, 5, 5, 4, 0},            /* Σ50，RSST 第二 H 形态，命中率 3% */
    {3, 4, 5, 5, 5, 5, 5, 5, 5, 5, 3, 0},            /* Σ50，自发现形态，命中率29% */
    {5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 0},            /* Σ47，自发现形态，命中率33% */
};

static bool make_hubcap_fam(int d, int fam, hubcap *H)
{
    if (fam < 0 || fam >= NFAM) return false;
    long sum = 0;
    for (int i = 1; i <= d; i++) {
        int v = fam_v[fam][i - 1];
        if (v <= 0) return false;
        H->x[i - 1] = i;
        H->y[i - 1] = i;
        H->v[i - 1] = v;
        sum += v;
    }
    H->ntri = d;
    return sum <= 10L * (d - 6);            /* 纯算术 (H2) 预算 */
}

/* ── 对抗：fork+exec verify_rv（逐字节壳）与原版 discharge，双验收 ── */
static const char *BC_ABS;      /* verify_rv 绝对路径（argv 注入） */
static const char *ORIG_ABS;    /* discharge 绝对路径（argv 注入） */

static int fight_one(const char *exe, const char *cand, char *out, size_t n)
{
    int p[2];
    if (pipe(p) != 0) return -1;
    pid_t pid = fork();
    if (pid == 0) {
        dup2(p[1], 2);
        close(p[0]); close(p[1]);
        execl(exe, exe, cand, (char *)0);
        _exit(127);
    }
    close(p[1]);
    ssize_t r = read(p[0], out, n - 1);
    close(p[0]);
    if (r < 0) r = 0;
    out[r] = 0;
    int st;
    waitpid(pid, &st, 0);
    return (WIFEXITED(st) && WEXITSTATUS(st) == 0) ? 0 : 1;
}

/* 返回 0 = 双验收通过；其余=失败（out 携带线索） */
static int fight(const char *cand, char *out, size_t n)
{
    char out2[256];
    int rc;
    rc = fight_one(BC_ABS, cand, out, n);
    if (rc != 0) return rc;
    rc = fight_one(ORIG_ABS, cand, out2, sizeof(out2));
    return rc;
}

/* ── 叶级对抗在环：前缀渐进构造（事件循环）。
 * 利用对抗器"逐行处理、首错即停"的特性：每次追加一个处置叶后 fight，
 * 错误行号 == 占位 Q.E.D. 行号 ⟹ 前缀全部有效（该叶被对抗器接受）；
 * 错误行号 == 该叶行号 ⟹ 该候选被拒，撤销并换下一候选。
 * 候选顺序：S（历史对称，本地 OutletForced/ReflForced 作线索排序）
 * → H（形态族，纯算术 (H2) 筛选）→ R（本地 reducible_walk 预判）
 * → 细分（C 行展开子层；同层链可多次细分）。
 * 全部候选穷尽 → 回溯（截断到层标记），父层继续。 ── */
typedef struct {
    axle cur;            /* 本层当前同层轴（随 ¬c 链演进） */
    int depth;
    int cnt_mark, sym_mark;
    int sym_idx, sv_k, sv_e;   /* S 扫描游标 */
    int s_done, r_done, h_fam; /* 处置段游标 */
    int last_n, last_t;        /* 上次细分位置（pick_next 全序推进） */
    int sub_failed;            /* 子层刚失败：先撤销本层 C 行再续 */
    int pre_c_cnt, pre_sym;    /* 本层最后一个 C 行写入前的标记 */
} frame;

static frame stk2[DEPTH_MAX + 4];
static const char *canddir = "out";
static long g_probes, g_accepts;       /* 进度观测 */
static int g_maxlen;
static long g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red;   /* 拒因分类 */
static long fam_acc[NFAM], fam_rej[NFAM];               /* per-fam 命中分布 */

/* ── L0 记忆化：叶裁决缓存（轴状态+候选 → 拒绝）。
 * 对抗器裁决是状态的确定函数（H: f(A,v)；S: g(A,T,k,ε)），DFS 回溯中
 * 相同状态重复出现时直接跳过已拒候选。128 位双哈希键防误跳。
 * 只缓存拒绝（接受即全局 FOUND 终止，无需缓存）。 ── */
#include <stdint.h>
typedef struct { uint64_t h1, h2; } mkey;
static mkey *mtab;
static size_t mcap, mcount;
static long g_memo_hit, g_memo_miss;

static uint64_t fnv1a(const void *data, size_t n, uint64_t h)
{
    const unsigned char *p = data;
    for (size_t i = 0; i < n; i++) { h ^= p[i]; h *= 1099511628211ULL; }
    return h;
}

static void memo_grow(void)
{
    size_t ncap = mcap ? mcap * 2 : (1u << 20);
    mkey *nt = calloc(ncap, sizeof(mkey));
    if (!nt) { fprintf(stderr, "memo alloc fail\n"); exit(30); }
    for (size_t i = 0; i < mcap; i++) {
        if (mtab[i].h1 == 0 && mtab[i].h2 == 0) continue;
        size_t j = (size_t)(mtab[i].h1 >> 32) & (ncap - 1);
        while (nt[j].h1 || nt[j].h2) j = (j + 1) & (ncap - 1);
        nt[j] = mtab[i];
    }
    free(mtab);
    mtab = nt; mcap = ncap;
}

/* 返回 1 = 已知拒绝（跳过）；0 = 未见（调用者 probe 后调 memo_add） */
static int memo_known(const mkey k)
{
    if (!mtab) return 0;
    size_t j = (size_t)(k.h1 >> 32) & (mcap - 1);
    while (mtab[j].h1 || mtab[j].h2) {
        if (mtab[j].h1 == k.h1 && mtab[j].h2 == k.h2) return 1;
        j = (j + 1) & (mcap - 1);
    }
    return 0;
}

static void memo_add(const mkey k)
{
    if (k.h1 == 0 && k.h2 == 0) return;
    if (mcap == 0 || mcount * 10 >= mcap * 7) memo_grow();
    size_t j = (size_t)(k.h1 >> 32) & (mcap - 1);
    while (mtab[j].h1 || mtab[j].h2) {
        if (mtab[j].h1 == k.h1 && mtab[j].h2 == k.h2) return;
        j = (j + 1) & (mcap - 1);
    }
    mtab[j] = k;
    mcount++;
}

/* 轴签名哈希基：low[0..5d] 与 upp[0..5d] */
static mkey axle_sig(const axle *A, uint64_t salt)
{
    int d = A->low[0];
    mkey k;
    k.h1 = fnv1a(A->low, sizeof(int) * (size_t)(5 * d + 1), salt);
    k.h2 = fnv1a(A->upp, sizeof(int) * (size_t)(5 * d + 1), ~salt);
    return k;
}

/* ── 消融开关（GEN_ABL=逗号分隔项）：
 *   nosym   — 禁用 S 对称叶
 *   norpred — 禁用 R 的本地预判（每节点盲 probe R 行）
 *   noh     — 禁用 H 毂盖叶
 *   fam10/fam3 — 族表截断为前 10 / 前 3 形态
 *   depth12 — 细分深度上限放宽到 12（默认 9）
 * 未列出的项保持默认全开。用于控制变量验证各模块贡献。 ── */
static int ab_no_sym, ab_no_rpred, ab_no_h;
static int ab_fam_limit = -1;          /* -1 = NFAM */
static int ab_depth_max = -1;          /* -1 = DEPTH_MAX */
static void ablation_init(void)
{
    const char *e = getenv("GEN_ABL");
    if (!e) return;
    if (strstr(e, "nosym")) ab_no_sym = 1;
    if (strstr(e, "norpred")) ab_no_rpred = 1;
    if (strstr(e, "noh")) ab_no_h = 1;
    if (strstr(e, "fam10")) ab_fam_limit = 10;
    if (strstr(e, "fam3")) ab_fam_limit = 3;
    if (strstr(e, "depth12")) ab_depth_max = 12;
    fprintf(stderr, "[abl] nosym=%d norpred=%d noh=%d fam<%d depth<%d\n",
            ab_no_sym, ab_no_rpred, ab_no_h,
            ab_fam_limit < 0 ? NFAM : ab_fam_limit,
            ab_depth_max < 0 ? DEPTH_MAX : ab_depth_max);
}

/* 追加一行 → 补占位 Q.E.D. → fight。返回：1=该行被接受（错误落在占位行），
 * 0=该行被拒（撤销由调用者 s->cnt-- 完成），2=完整通过（FOUND）。 */
static int probe_line(int d, pseq *s, const pline *l,
                      const char *cand, char *hint, size_t hn)
{
    seq_add(s, *l);
    write_present(cand, d, s);
    int rc = fight(cand, hint, hn);
    g_probes++;
    if (rc == 0) return 2;
    int N = 0;
    char *p = strstr(hint, "on line ");
    if (p) N = atoi(p + 8);
    if (N == s->cnt + 2) {
        g_accepts++;
        if (s->cnt > g_maxlen) g_maxlen = s->cnt;
        return 1;      /* 占位行号（内容 cnt 行 + Degree/占位偏移 2） */
    }
    if (getenv("GEN_DBG"))
        fprintf(stderr, "PL kind=%d lvl=%d fileline=%d rc=%d N=%d\n",
                l->kind, l->lvl, s->cnt + 2 - 1, rc, N);
    if (l->kind == K_H) {
        if (strstr(hint, "upper bound")) g_rej_h1++;
        else if (strstr(hint, "(H2)") || strstr(hint, "cost")) g_rej_h2++;
        else g_rej_h2++;
    } else if (l->kind == K_S) g_rej_sym++;
    else if (l->kind == K_R) g_rej_red++;
    if (N < s->cnt + 2) { s->cnt--; return 0; }
    fprintf(stderr, "unexpected error beyond placeholder: %s\n", hint);
    exit(9);
}

static int build_loop(int d, pseq *s)
{
    axle root;
    axle_init(&root, d);
    nsyms = 0;
    memset(cond_n, 0, sizeof(cond_n));
    memset(cond_m, 0, sizeof(cond_m));

    int top = 0;
    memset(&stk2[0], 0, sizeof(stk2[0]));
    stk2[0].cur = root;
    stk2[0].depth = 0;
    stk2[0].cnt_mark = 0;
    stk2[0].sym_mark = 0;

    char cand[512], hint[1024];
    snprintf(cand, sizeof(cand), "%s/pgen-%d", canddir, d);

    while (top >= 0) {
        frame *F = &stk2[top];
        int accepted = 0;
        if (g_probes / 500 != (g_probes + 1) / 500) {
            fprintf(stderr, "[prog] probes=%ld accepts=%ld maxlen=%d top=%d depth=%d len=%d | rej H1=%ld H2=%ld S=%ld R=%ld | memo hit=%ld miss=%ld\n",
                    g_probes + 1, g_accepts, g_maxlen, top, F->depth, s->cnt,
                    g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red,
                    g_memo_hit, g_memo_miss);
            fprintf(stderr, "[fam] ");
            for (int f = 0; f < NFAM; f++)
                fprintf(stderr, "%ld/%ld ", fam_acc[f], fam_acc[f] + fam_rej[f]);
            fprintf(stderr, "\n");
        }

        /* 子层失败返回：撤销本层最后的 C 行（[D] 同层链中相邻 C 行之间
         * 必须夹一个已成功的子断言，级差恰 1），然后在 ¬c 轴上重走处置。 */
        if (F->sub_failed) {
            F->sub_failed = 0;
            s->cnt = F->pre_c_cnt;
            nsyms = F->pre_sym;
        }

        /* --- S 对称叶 --- */
        while (!ab_no_sym && !F->s_done && !accepted) {
            int found = 0, hk = 0, he = 0, hl = 0, hm = 0;
            while (!found && F->sym_idx < nsyms) {
                sym_entry *E = &syms[F->sym_idx];
                for (; F->sv_k < d && !found; F->sv_k++) {
                    for (; F->sv_e < 2 && !found; F->sv_e++) {
                        int okv = F->sv_e
                            ? ReflForced_local(&F->cur, &E->T, F->sv_k + 1)
                            : OutletForced_local(&F->cur, &E->T, F->sv_k + 1);
                        if (okv) {
                            hk = F->sv_k; he = F->sv_e;
                            hl = E->src_level; hm = E->src_line;
                            found = 1;
                        }
                    }
                    if (!found) F->sv_e = 0;
                }
                if (!found) { F->sym_idx++; F->sv_k = 0; F->sv_e = 0; }
            }
            if (!found) { F->s_done = 1; break; }
            /* 游标推进越过当前命中 */
            F->sv_e++;
            pline l = { .lvl = F->depth, .kind = K_S,
                        .sk = hk, .se = he, .sl = hl, .sm = hm };
            mkey sk = axle_sig(&F->cur, 0x53594DLL);
            sym_entry *SE = &syms[F->sym_idx];
            sk.h1 = fnv1a(SE->T.pos, sizeof(int) * (size_t)SE->T.nolines, sk.h1);
            sk.h1 = fnv1a(SE->T.low, sizeof(int) * (size_t)SE->T.nolines, sk.h1);
            sk.h1 = fnv1a(SE->T.upp, sizeof(int) * (size_t)SE->T.nolines, sk.h1);
            sk.h2 = fnv1a(&hk, sizeof(int), sk.h2);
            sk.h2 = fnv1a(&he, sizeof(int), sk.h2);
            if (memo_known(sk)) { g_memo_hit++; continue; }
            g_memo_miss++;
            int pr = probe_line(d, s, &l, cand, hint, sizeof(hint));
            if (pr == 2) return 1;
            if (pr == 1) accepted = 1;
            else memo_add(sk);           /* 记录拒绝 */
        }
        if (accepted) { top--; continue; }

        /* --- R 可约叶（默认：本地预判通过才试，省 fight；norpred 消融：盲 probe） --- */
        if (!F->r_done) {
            F->r_done = 1;
            if (ab_no_rpred || reducible_walk(&F->cur)) {
                pline l = { .lvl = F->depth, .kind = K_R };
                int pr = probe_line(d, s, &l, cand, hint, sizeof(hint));
                if (pr == 2) return 1;
                if (pr == 1) accepted = 1;
            }
        }
        if (accepted) { top--; continue; }

        /* --- H 毂盖叶（形态族逐个试；(H1) 由对抗器裁决；L0 记忆化跳过已拒组合） --- */
        {
            int famlim = ab_fam_limit < 0 ? NFAM : ab_fam_limit;
            while (!ab_no_h && F->h_fam < famlim && !accepted) {
                hubcap H;
                int fam = F->h_fam++;
                if (F->depth < 1) continue;
                if (!make_hubcap_fam(F->cur.low[0], fam, &H)) continue;
                mkey k = axle_sig(&F->cur, 0x4831ULL);
                k.h1 = fnv1a(H.v, sizeof(int) * (size_t)H.ntri, k.h1);
                k.h2 = fnv1a(H.v, sizeof(int) * (size_t)H.ntri, k.h2 ^ 0x9E3779B97F4A7C15ULL);
                if (memo_known(k)) { g_memo_hit++; continue; }
                g_memo_miss++;
                pline l = { .lvl = F->depth, .kind = K_H };
                l.ntri = H.ntri;
                for (int i = 0; i < H.ntri; i++) { l.x[i] = H.x[i]; l.y[i] = H.y[i]; l.v[i] = H.v[i]; }
                int pr = probe_line(d, s, &l, cand, hint, sizeof(hint));
                if (pr == 2) return 1;
                if (pr == 1) { accepted = 1; fam_acc[fam]++; }
                else { memo_add(k); fam_rej[fam]++; }
            }
        }
        if (accepted) { top--; continue; }

        /* --- 细分（C 行展开子层） --- */
        int n = 0, m = 0;
        int dmax_eff = ab_depth_max < 0 ? DEPTH_MAX : ab_depth_max;
        if (F->depth >= dmax_eff ||
            !pick_next(&F->cur, F->last_n, F->last_t, &n, &m)) {
            s->cnt = F->cnt_mark;          /* 整枝回溯 */
            nsyms = F->sym_mark;
            top--;
            if (top >= 0) stk2[top].sub_failed = 1;
            continue;
        }
        F->last_n = n; F->last_t = m;
        F->pre_c_cnt = s->cnt;             /* C 行写入前标记（子层失败时撤销到此处） */
        F->pre_sym = nsyms;
        /* sym 候选记录（对照 rv CheckCondition cond 数组语义） */
        {
            bool good = true;
            for (int i = 0; i <= F->depth; i++)
                if (cond_n[i] <= 0 || cond_n[i] > 2 * d) { good = false; break; }
            if (good && nsyms < (int)(sizeof(syms) / sizeof(syms[0]))) {
                sym_entry *E = &syms[nsyms++];
                E->src_level = F->depth;
                E->src_line = s->cnt + 2;
                E->T.nolines = F->depth + 1;
                E->T.number = 0;
                E->T.value = 1;
                for (int i = 0; i <= F->depth; i++) {
                    E->T.pos[i] = cond_n[i];
                    if (cond_m[i] > 0) {
                        E->T.low[i] = cond_m[i];
                        E->T.upp[i] = INFTY;
                    } else {
                        E->T.low[i] = 5;
                        E->T.upp[i] = -cond_m[i];
                    }
                }
            }
        }
        cond_n[F->depth] = n;
        cond_m[F->depth] = m;
        cond_n[F->depth + 1] = 0;
        cond_m[F->depth + 1] = 0;
        pline l = { .lvl = F->depth, .kind = K_C, .n = n, .m = m };
        seq_add(s, l);                      /* C 行不单独 fight（pick 保证兼容） */
        axle AP = apply_c(&F->cur, n, m);
        F->cur = apply_neg(&F->cur, n, m);
        top++;
        memset(&stk2[top], 0, sizeof(stk2[top]));
        stk2[top].cur = AP;
        stk2[top].depth = F->depth + 1;
        stk2[top].cnt_mark = s->cnt;
        stk2[top].sym_mark = nsyms;
    }
    return 0;
}

/* ── 主流程 ── */
/* （旧的一次性 search 已由上方 build_loop（叶级对抗在环）取代。） */

/* ── 主流程 ── */
static int dmin = D_MIN, dmax = D_MAX;

int main(int argc, char **argv)
{
    if (argc < 4 || argv[2][0] != '/' || argv[3][0] != '/') {
        fprintf(stderr,
            "usage: gen <d|all> </abs/path/verify_rv> </abs/path/discharge> [canddir]\n"
            "（外部路径必须为绝对路径；运行目录须为 rsst/code，验证器从 cwd 读 rules）\n");
        return 2;
    }
    BC_ABS = argv[2];
    ORIG_ABS = argv[3];
    if (argc >= 5) canddir = argv[4];
    ablation_init();
    if (load_confs("unavoidable.conf") < 0) return 3;
    for (int h = 0; h < nconf; h++)
        make_question(confmat[h], questions[h]);
    printf("Loaded %d configurations.\n", nconf);

    int ds[8], nd = 0;
    if (strcmp(argv[1], "all") == 0)
        for (int d = dmin; d <= dmax; d++) ds[nd++] = d;
    else
        ds[nd++] = atoi(argv[1]);

    char cand[512], hint[1024];
    (void)hint; (void)cand;
    for (int k = 0; k < nd; k++) {
        int d = ds[k];
        load_outlets(d);
        if (build_loop(d, &(pseq){0})) {
            printf("FOUND d=%d -> %s（双验收通过：verify_rv + 原版 discharge）\n",
                   d, canddir);
        } else {
            printf("NOT_FOUND(策略未完备) d=%d\n", d);
        }
        printf("[stats] probes=%ld accepts=%ld maxlen=%d | rej H1=%ld H2=%ld S=%ld R=%ld\n"
               "[fam] ",
               g_probes, g_accepts, g_maxlen, g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red);
        for (int f = 0; f < NFAM; f++)
            printf("%ld/%ld ", fam_acc[f], fam_acc[f] + fam_rej[f]);
        printf("\n");
    }
    return 0;
}
