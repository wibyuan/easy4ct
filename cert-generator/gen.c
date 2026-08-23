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
#define DEPTH_MAX 8              /* 细分深度上限 */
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
enum { K_C = 0, K_R, K_H };
typedef struct {
    int lvl;
    int kind;
    int n, m;                 /* K_C */
    int x[12], y[12], v[12], ntri;   /* K_H */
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

/* 启发式选首要点：先压低轮辐上界（骨架所需），再提下界，再处理帽（rsst 树形） */
static bool pick(const axle *A, int *pn, int *pm)
{
    int d = A->low[0];
    for (int i = 1; i <= d; i++) {
        if (A->low[i] == A->upp[i]) continue;
        if (A->upp[i] == INFTY && A->low[i] <= 8) { *pn = i; *pm = -8; return true; }
        if (A->upp[i] <= 8 && A->low[i] + 1 <= A->upp[i]) { *pn = i; *pm = A->low[i] + 1; return true; }
        if (A->upp[i] == INFTY && A->low[i] == 9) continue;   /* 9..12 不可细分 */
    }
    for (int i = 1; i <= d; i++) {          /* 帽 */
        int n = d + i;
        if (A->low[n] == A->upp[n]) continue;
        if (A->upp[n] == INFTY && A->low[n] <= 8) { *pn = n; *pm = -8; return true; }
        if (A->upp[n] <= 8 && A->low[n] + 1 <= A->upp[n]) { *pn = n; *pm = A->low[n] + 1; return true; }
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

static int OutletPermitted_local(const axle *A, const outlet *T, int x)
{
    int d = A->low[0];
    x--;
    for (int i = 0; i < T->nolines; i++) {
        int p = T->pos[i];
        p = x + (p - 1) % d < d ? p + x : p + x - d;
        if (T->low[i] > A->upp[p] || T->upp[i] < A->low[p])
            return 0;
    }
    return T->value;
}

/* CheckBound：对照 rv（递归接受/拒绝定位出口；(H1) 的上界核算）
 * 返回：2=成功（不等式成立/可约旋回），1=硬失败（rv 的 Error：f>v 且不可约，
 *        整个毂盖验证终止），0=该枝失败（可回溯换下一候选）。 */
static bool CheckBound_local(const axle *A, const posout *posout,
                             const int s[], int maxch);

static int CheckBound_aux(const axle *A0, const posout *posout, int *s,
                          int maxch, int pos, int depth, int lineno)
{
    (void) lineno;
    axle *A = (axle *)A0;
    int d = A->low[0];
    int forcedch = 0, allowedch = 0;
    for (int i = 0; s[i] < 99; i++) {
        if (s[i] > 0) forcedch += posout[i].T->value;
        if (s[i]) continue;
        if (OutletForced_local(A, posout[i].T, posout[i].x)) {
            s[i] = 1;
            forcedch += posout[i].T->value;
        } else if (!OutletPermitted_local(A, posout[i].T, posout[i].x))
            s[i] = -1;
        else if (posout[i].T->value > 0)
            allowedch += posout[i].T->value;
    }
    if (getenv("GEN_DBG"))
        fprintf(stderr, "CB d=%d pos=%d forced=%d allowed=%d maxch=%d\n",
                d, pos, forcedch, allowedch, maxch);
    if (forcedch + allowedch <= maxch)
        return 2;
    if (forcedch > maxch) {
        bool rw = reducible_walk(A);
        if (getenv("GEN_DBG")) {
            fprintf(stderr, "RW at CB pos=%d -> %s\n", pos, rw ? "TRUE" : "false");
            fprintf(stderr, "AX: %d:", d);
            for (int q = 1; q <= 5 * d; q++) {
                if (A->low[q] == 5 && A->upp[q] == INFTY) continue;
                fprintf(stderr, " %d:%d", q, A->low[q]);
                if (A->low[q] != A->upp[q])
                    fprintf(stderr, A->upp[q] == INFTY ? "+" : "%d", A->upp[q]);
            }
            fprintf(stderr, "\n");
            fprintf(stderr, "E: [5][5]=%d [11][5]=%d [6][5]=%d [11][8]=%d\n",
                    edgelist[5][5][0], edgelist[11][5][0],
                    edgelist[6][5][0], edgelist[11][8][0]);
        }
        /* rv 第 (4) 步：可约则成功，否则 Error（整个毂盖判定失败） */
        return rw ? 2 : 1;
    }
    /* 逐个尝试可选定位出口：接受则递归，拒绝则更新 allowedch */
    int i = pos;
    while (s[i] < 99) {
        if (s[i] != 0 || posout[i].T->value < 0) { i++; continue; }
        int x = posout[i].x;
        axle AA = *A;
        const outlet *T = posout[i].T;
        for (int k = 0; k < T->nolines; k++) {
            int p = T->pos[k];
            p = x - 1 + (p - 1) % d < d ? p + x - 1 : p + x - 1 - d;
            if (T->low[k] > AA.low[p]) AA.low[p] = T->low[k];
            if (T->upp[k] < AA.upp[p]) AA.upp[p] = T->upp[k];
            if (AA.low[p] > AA.upp[p]) return 0;
        }
        bool good = true;
        for (int j = 0; j < i; j++)
            if (s[j] == -1 && OutletForced_local(&AA, posout[j].T, posout[j].x)) {
                good = false;
                break;
            }
        if (good) {
            int *sp = malloc((2 * MAXOUT + 1) * sizeof(int));
            memcpy(sp, s, (2 * MAXOUT + 1) * sizeof(int));
            sp[i] = 1;
            int ret = CheckBound_aux(&AA, posout, sp, maxch, i + 1, depth + 1, lineno);
            free(sp);
            if (ret == 2) return 2;
            if (ret == 1) return 1;
        }
        s[i] = -1;
        allowedch -= T->value;
        if (allowedch + forcedch <= maxch)
            return 2;
        i++;
    }
    return 0;
}

static bool CheckBound_local(const axle *A, const posout *posout,
                             const int s[], int maxch)
{
    int *sp = malloc((2 * MAXOUT + 1) * sizeof(int));
    memcpy(sp, s, (2 * MAXOUT + 1) * sizeof(int));
    int ret = CheckBound_aux(A, posout, sp, maxch, 0, 0, 0);
    free(sp);
    if (getenv("GEN_DBG"))
        fprintf(stderr, "CBL -> %d\n", ret);
    return ret == 2;
}

/* 毂盖：结构合法 + (H1) 每成员 CheckBound ≤ v_i + (H2) 预算 */
static bool hubcap_ok(const axle *A, int d, const hubcap *H)
{
    int total = 0;
    int covered[12], aux[12];
    for (int i = 1; i <= d; i++) covered[i] = aux[i] = 0;
    for (int i = 0; i < H->ntri; i++) {
        int x = H->x[i], y = H->y[i];
        if (x < 1 || x > d || y < 1 || y > d) return false;
        if (x == y) {
            total += 2 * H->v[i];
            if (covered[x]) return false;
            covered[x] = -1;
        } else {
            total += (aux[x] = H->v[i]);
            if (covered[x] == -1 || covered[y] == -1) return false;
            covered[x] = covered[x] == 0 ? y : -1;
            covered[y] = covered[y] == 0 ? x : -1;
        }
    }
    for (int i = 1; i <= d; i++) {
        if (covered[i] == 0) return false;
        if (covered[i] == -1) continue;
        if (covered[covered[i]] != i) return false;
        total += aux[i];
    }
    if (total > 20 * (d - 6) + 1)
        return false;
    posout po[2 * MAXOUT + 2];
    int s[2 * MAXOUT + 1];
    for (int i = 0; i < H->ntri; i++) {
        int j = 0;
        for (; j < nouts; j++) {
            po[j].T = &outlets[j];
            po[j].x = H->x[i];
            s[j] = 0;
        }
        if (H->x[i] != H->y[i])
            for (; j < 2 * nouts; j++) {
                po[j].T = &outlets[j - nouts];
                po[j].x = H->y[i];
                s[j] = 0;
            }
        s[j] = 99;
        bool ok = CheckBound_local(A, po, s, H->v[i]);
        if (getenv("GEN_DBG"))
            fprintf(stderr, "HC member (%d,%d,%d): %s\n", H->x[i], H->y[i], H->v[i],
                    ok ? "PASS" : "FAIL");
        if (!ok)
            return false;
    }
    return true;
}


static bool make_hubcap(int d, int mode, int off, hubcap *H)
{
    if (mode != 0 && mode != 1) return false;
    if (mode == 0) {
        int base = (10 * (d - 6)) / d + off;             /* Σv_i = d*base ≤ 10(d-6)（约） */
        if (base < 1) return false;
        for (int i = 1; i <= d; i++) { H->x[i - 1] = i; H->y[i - 1] = i; H->v[i - 1] = base; }
        H->ntri = d;
    } else {
        int base = (10 * (d - 6)) / (2 * d) + off;       /* Σv_i = 2d*base */
        if (base < 1) return false;
        int n = 0;
        for (int i = 1; i <= d; i++) {
            int j = (i == d) ? 1 : i + 1;
            H->x[n] = i; H->y[n] = j; H->v[n] = base; n++;
        }
        H->ntri = n;
    }
    return true;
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

/* ── 搜索：递归构造断言树（分支定界：R 叶 / 毂盖叶（本地验证）/ 细分）── */
static int search(axle *A, int depth, pseq *s, int *attempts)
{
    if (*attempts <= 0) return 0;
    (*attempts)--;
    /* 叶 1：可约（完整栈判据，对应对抗器 R 行） */
    if (reducible_walk(A)) {
        pline l = { .lvl = depth, .kind = K_R };
        seq_add(s, l);
        return 1;
    }
    /* 叶 2：毂盖（枚举变体并本地核验 (H1)(H2)；全不过则回退细分） */
    {
        int d = A->low[0];
        for (int mode = 0; mode < 2; mode++)
            for (int off = -4; off <= 8; off++) {
                hubcap H;
                if (!make_hubcap(d, mode, off, &H)) continue;
                if (!hubcap_ok(A, d, &H)) continue;
                pline l = { .lvl = depth, .kind = K_H };
                l.ntri = H.ntri;
                for (int i = 0; i < H.ntri; i++) { l.x[i] = H.x[i]; l.y[i] = H.y[i]; l.v[i] = H.v[i]; }
                seq_add(s, l);
                return 1;
            }
    }
    /* 非叶：细分 */
    if (depth >= DEPTH_MAX) return 0;
    int n, m;
    if (!pick(A, &n, &m)) return 0;
    axle AP = apply_c(A, n, m);
    axle AN = apply_neg(A, n, m);
    pline l = { .lvl = depth, .kind = K_C, .n = n, .m = m };
    seq_add(s, l);
    *A = AP;
    if (search(A, depth + 1, s, attempts)) return 1;
    *A = AN;
    if (search(A, depth + 1, s, attempts)) return 1;
    return 0;
}

/* ── 主流程 ── */
static const char *canddir = "out";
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
    for (int k = 0; k < nd; k++) {
        int d = ds[k];
        axle A;
        axle_init(&A, d);
        load_outlets(d);
        pseq s = {0};
        int attempts = 6000;
        bool found = false;
        if (search(&A, 0, &s, &attempts)) {
            snprintf(cand, sizeof(cand), "%s/pgen-%d", canddir, d);
            write_present(cand, d, &s);
            int rc = fight(cand, hint, sizeof(hint));
            if (rc == 0) {
                printf("FOUND d=%d -> %s（双验收通过）\n", d, cand);
                found = true;
            } else {
                char *lh = strstr(hint, "line");
                printf("candidate d=%d rejected (hint: %s)\n", d, lh ? lh : hint);
            }
        }
        if (!found)
            printf("NOT_FOUND(策略未完备) d=%d\n", d);
    }
    return 0;
}
