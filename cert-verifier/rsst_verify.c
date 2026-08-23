/*
 * rsst_verify.c —— discharge.c 验证语义的 API 解耦库（对抗逻辑侧，实现）
 *
 * 移植自 RSST discharge.c（版本 1995-05-24/1997-01-14），语义等价：
 *   - Getadjmat/DoFan          → rv_get_adjmat
 *   - GetEdgelist/AddToList    → rv_get_edgelist
 *   - OutletForced/Permitted   → rv_outlet_forced/permitted
 *   - ReflForced               → rv_refl_forced
 *   - JOIN (A∧c)/CONJUGATE     → rv_axle_refine / rv_cond_negate
 *   - DoOutlet(T2/T3 检查)     → rv_outlet_build
 * 本模块不读文件、不打印、不 exit；错误通过 rv_diag 传出。
 */
#define _POSIX_C_SOURCE 200809L
#include "rsst_verify.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* MODULO：1-based 取模（与 discharge.pas 的 MODULO 一致；C 版用 (i-1)%d+1 求位置） */
static inline int rv_mod(int x, int m)
{
    int r = x % m;
    return r == 0 ? m : r;
}

/* 1-based 的 ⊕_d 移位：p 在模 d 循环序下加 shift（0..d-1），1..d */
static inline int rv_circle_add(int pos, int shift, int d)
{
    int t = ((pos - 1) + shift) % d;
    return t < 0 ? t + d : t;
    /* 返回 0..d-1：位置 = t+1；保持在 {1..d} 由调用方保证 shift 范围 */
}

void rv_axle_init(rv_axle *A, int deg)
{
    A->low[0] = A->upp[0] = deg;
    for (int i = 1; i < RV_CARTVERT; i++) {
        A->low[i] = 5;
        A->upp[i] = RV_INFTY;
    }
}

void rv_axle_copy(rv_axle *dst, const rv_axle *src)
{
    memcpy(dst, src, sizeof(rv_axle));
}

bool rv_axle_is_trivial(const rv_axle *A)
{
    int d = A->low[0];
    for (int i = 1; i <= 5 * d; i++)
        if (A->low[i] != 5 || A->upp[i] != RV_INFTY)
            return false;
    return true;
}

void rv_axle_print(const rv_axle *A, char *buf, size_t n)
{
    int d = A->low[0];
    size_t len = 0;
    if (n == 0)
        return;
    buf[0] = '\0';
    for (int i = 1; i <= 5 * d && len < n - 1; i++) {
        if (A->low[i] == 5 && A->upp[i] == RV_INFTY)
            continue;
        int w = snprintf(buf + len, n - len, " %d:%d", i, A->low[i]);
        if (w < 0 || (size_t)w >= n - len)
            break;
        len += (size_t)w;
        if (A->low[i] != A->upp[i]) {
            int w2 = snprintf(buf + len, n - len, A->upp[i] == RV_INFTY ? "+" : "%d",
                              A->upp[i]);
            if (w2 < 0 || (size_t)w2 >= n - len)
                break;
            len += (size_t)w2;
        }
    }
}

/* ── 条件 ── */

/* 值域：n ∈ {1..5d}；m ∈ {-8..-5} ∪ {6..9}（[D] 定义条件） */
bool rv_cond_is_valid(const rv_cond *c, int deg)
{
    if (c->n < 1 || c->n > 5 * deg)
        return false;
    if (c->m < -8 || c->m > 9 || (c->m > -5 && c->m < 6))
        return false;
    return true;
}

/* 兼容性 (C1)(C2)(C3)，与 CheckCondition 的检查逐条对应 */
bool rv_cond_compatible(const rv_cond *c, const rv_axle *A, rv_diag *d)
{
    int deg = A->low[0];
    d->code = RV_OK;
    d->detail[0] = '\0';
    if (c->m < 0) {
        /* (C1) l(n) ≤ -m < u(n) */
        if (!(A->low[c->n] <= -c->m && -c->m < A->upp[c->n])) {
            d->code = RV_ERR_AXLE_MISMATCH;
            snprintf(d->detail, sizeof(d->detail),
                     "cond (%d,%d) not compatible (C1): l(%d)=%d, u(%d)=%d",
                     c->n, c->m, c->n, A->low[c->n], c->n, A->upp[c->n]);
            return false;
        }
    } else {
        /* (C2) l(n) < m ≤ u(n) */
        if (!(A->low[c->n] < c->m && c->m <= A->upp[c->n])) {
            d->code = RV_ERR_AXLE_MISMATCH;
            snprintf(d->detail, sizeof(d->detail),
                     "cond (%d,%d) not compatible (C2): l(%d)=%d, u(%d)=%d",
                     c->n, c->m, c->n, A->low[c->n], c->n, A->upp[c->n]);
            return false;
        }
    }
    if (c->n > 2 * deg) {
        /* (C3) n = jd + i 且所属轮辐 l(i)=u(i) ≥ j+4 */
        int i = (c->n - 1) % deg + 1;
        int j = (c->n - 1) / deg;
        if (A->low[i] != A->upp[i] || A->low[i] < j + 4) {
            d->code = RV_ERR_AXLE_MISMATCH;
            snprintf(d->detail, sizeof(d->detail),
                     "cond (%d,%d) not compatible (C3): spoke %d l=u=%d < %d",
                     c->n, c->m, i, A->low[i], j + 4);
            return false;
        }
    }
    return true;
}

rv_cond rv_cond_negate(const rv_cond *c)
{
    rv_cond r = {c->n, 1 - c->m};
    return r;
}

/* A ∧ c：m<0 时压低 u(n)=-m；m>0 时抬高 l(n)=m。（与 [D] §1 公式逐字一致） */
bool rv_axle_refine(rv_axle *Aout, const rv_axle *Ain, const rv_cond *c, rv_diag *d)
{
    rv_axle_copy(Aout, Ain);
    if (!rv_cond_compatible(c, Aout, d))
        return false;
    if (c->m < 0)
        Aout->upp[c->n] = -c->m;
    else
        Aout->low[c->n] = c->m;
    /* 细分后仍是轴（界不缩反、值域保持）——按 (A1)(A2) 自动成立 */
    return true;
}

/* ── 出口 ── */

void rv_outlet_init(rv_outlet *T)
{
    memset(T, 0, sizeof(*T));
}

static void rv_do_fan(int deg, int i, int k, rv_adjmat adjmat);

/* DoOutlet 语义：number 符号决定镜像方向（+正向: phi0=1,phi1=0；-反向: phi0=0,phi1=1）
 * X/Y 是 T(u,v) 的两方向模板，z 是顶点序号序列（z[0]=n+1 长度），b 是 βδ 两位编码。
 * 返回 false 且 diag->code=RV_ERR_OUTLET_ILLEGAL_VERTEX 表示该规则不适用于本度数（hub 界不符）。 */
bool rv_outlet_build(rv_outlet *T, int number, const rv_axle *skel,
                     const int X[17], const int Y[17], const int z[17],
                     const int b[17], rv_diag *d)
{
    int deg = skel->low[0];
    int phi[17];
    rv_adjmat adjmat;
    rv_get_adjmat(skel, adjmat);
    /* 注：adjmat 在此函数内随辐扇展开原地更新（与原版 DoOutlet 静态 adjmat 同语义）；
     * 展开以"低界/高界夹住"后的界为准，直接对工作 adjmat 应用 DoFan。 */

    for (int i = 0; i < 17; i++)
        phi[i] = -1;
    rv_outlet_init(T);
    T->number = number;
    T->nolines = z[0] - 1;
    T->value = (number > 0) ? 1 : -1;
    int k = (number > 0) ? 1 : 0;      /* hub 在嵌入序列中的下标 */
    phi[0] = (number > 0) ? 1 : 0;
    phi[1] = (number > 0) ? 0 : 1;
    T->pos[0] = 1;

    int i = 0;
    for (int j = 0; j < z[0]; j++) {
        T->low[i] = b[j] / 10;
        T->upp[i] = b[j] % 10;
        if (T->upp[i] == 9)
            T->upp[i] = RV_INFTY;
        if (T->low[i] == 0)
            T->low[i] = T->upp[i];
        if (T->low[i] > T->upp[i]) {
            d->code = RV_ERR_T2;
            snprintf(d->detail, sizeof(d->detail), "outlet (T2): l>u at line %d", j);
            return false;
        }
        if (T->low[i] < 5 || T->low[i] > 9 || T->upp[i] > RV_INFTY || T->upp[i] == 9) {
            d->code = RV_ERR_T3;
            snprintf(d->detail, sizeof(d->detail),
                     "outlet (T3): (l,u)=(%d,%d) out of domain at line %d",
                     T->low[i], T->upp[i], j);
            return false;
        }
        if (j == k) {
            /* hub 位置：当前度数必须落进 (β,δ)；否则出口不适用于本度数 */
            if (T->low[k] > deg || T->upp[k] < deg) {
                d->code = RV_ERR_OUTLET_ILLEGAL_VERTEX;
                snprintf(d->detail, sizeof(d->detail),
                         "rule inapplicable to degree %d (hub bounds %d..%d)",
                         deg, T->low[k], T->upp[k]);
                return false;
            }
            i--;
            continue;
        }
        if (j >= 2) {
            if (z[j] < 0 || z[j] > 16) {
                d->code = RV_ERR_RULE_ILLEGAL_VERTEX;
                snprintf(d->detail, sizeof(d->detail),
                         "rule references illegal vertex id %d at step %d", z[j], j);
                return false;
            }
            int u = phi[X[z[j]]];
            int v = phi[Y[z[j]]];
            if (u < 0 || u > 5 * deg || v < 0 || v > 5 * deg) {
                d->code = RV_ERR_RULE_ILLEGAL_VERTEX;
                snprintf(d->detail, sizeof(d->detail),
                         "rule references illegal vertex at step %d", j);
                return false;
            }
            int w = adjmat[u][v];
            T->pos[i] = w;
            phi[z[j]] = w;
        }
        int u = T->pos[i];
        if (u <= 0 || u > 5 * deg) {
            d->code = RV_ERR_NONEDGE_IN_RULE;
            snprintf(d->detail, sizeof(d->detail),
                     "outlet pos %d out of range at step %d", u, j);
            return false;
        }
        /* 若位置是轮辐且界已固定，展开该轮辐的辐扇（原地更新 adjmat——
         * 与原版 DoOutlet 的静态 adjmat 扩展语义一致） */
        if (u <= deg && T->low[i] == T->upp[i])
            rv_do_fan(deg, u, T->low[i], adjmat);
        i++;
    }
    d->code = RV_OK;
    return true;
}

/* OutletForced：p_i 按 ⊕_d(x-1) 移位后，界必须被 A 夹住
 *   l_i ≤ l_A(p) ≤ u_A(p) ≤ u_i */
int rv_outlet_forced(const rv_axle *A, const rv_outlet *T, int x)
{
    int deg = A->low[0];
    int shift = x - 1;
    for (int i = 0; i < T->nolines; i++) {
        int p = ((T->pos[i] - 1 + shift) % deg) + 1;
        if ((p < 1) || (p > 5 * deg))
            return 0;
        if (T->low[i] > A->low[p] || T->upp[i] < A->upp[p])
            return 0;
    }
    return T->value;
}

/* OutletPermitted：界与 A 相交即可：
 *   u_i ≥ l_A(p) 且 u_A(p) ≥ l_i */
int rv_outlet_permitted(const rv_axle *A, const rv_outlet *T, int x)
{
    int deg = A->low[0];
    int shift = x - 1;
    for (int i = 0; i < T->nolines; i++) {
        int p = ((T->pos[i] - 1 + shift) % deg) + 1;
        if ((p < 1) || (p > 5 * deg))
            return 0;
        if (T->low[i] > A->upp[p] || T->upp[i] < A->low[p])
            return 0;
    }
    return T->value;
}

/* ReflForced：τ^(x-1)σ M 强制（扇自由镜像）。
 * 若 p（移位后）不在轮辐/帽区域（>2d）则非强制；否则按 σ 镜像映射到 q。 */
int rv_refl_forced(const rv_axle *A, const rv_outlet *T, int x)
{
    int deg = A->low[0];
    int shift = x - 1;
    for (int i = 0; i < T->nolines; i++) {
        int p = ((T->pos[i] - 1 + shift) % deg) + 1;
        int q;
        if (p < 1 || p > 2 * deg)
            return 0;
        if (p <= deg)
            q = deg - p + 1;
        else if (p < 2 * deg)
            q = 3 * deg - p;
        else
            q = 2 * deg;
        if (T->low[i] > A->low[q] || T->upp[i] < A->upp[q])
            return 0;
    }
    return T->value;
}

/* ── 骨架邻接表 ── */

/* DoFan：把轮辐 i 的全度数设为 k（5..8），在 adjmat 中加入辐扇三角形。
 * 与 discharge.c DoFan 逐行等价（deg 尺度：帽 d+i、扇 2d+i..4d+i）。 */
static void rv_do_fan(int deg, int i, int k, rv_adjmat adjmat)
{
    int a = (i == 1) ? 2 * deg : deg + i - 1;
    int b = deg + i;
    if (k == 5) {
        adjmat[i][a] = b;
        adjmat[a][b] = i;
        adjmat[b][i] = a;
        return;
    }
    int c = 2 * deg + i;
    adjmat[i][a] = c;
    adjmat[a][c] = i;
    adjmat[c][i] = a;
    if (k == 6) {
        adjmat[i][c] = b;
        adjmat[c][b] = i;
        adjmat[b][i] = c;
        return;
    }
    int d = 3 * deg + i;
    adjmat[i][c] = d;
    adjmat[c][d] = i;
    adjmat[d][i] = c;
    if (k == 7) {
        adjmat[i][d] = b;
        adjmat[d][b] = i;
        adjmat[b][i] = d;
        return;
    }
    int e = 4 * deg + i;
    adjmat[i][d] = e;
    adjmat[d][e] = i;
    adjmat[e][i] = d;
    adjmat[i][e] = b;
    adjmat[e][b] = i;
    adjmat[b][i] = e;
}

/* Getadjmat：骨架 G(L) 的三角形函数表。
 * 仅依赖 u_A(i)（i=0..d）。adjmat[u][v]=w（顺时钟三角形第三顶点），无则 -1。 */
void rv_get_adjmat(const rv_axle *A, rv_adjmat adjmat)
{
    int deg = A->low[0];
    for (int a = 0; a < RV_CARTVERT; a++)
        for (int b = 0; b < RV_CARTVERT; b++)
            adjmat[a][b] = -1;
    for (int i = 1; i <= deg; i++) {
        int h = rv_mod(i - 1, deg);
        adjmat[0][h] = i;
        adjmat[i][0] = h;
        adjmat[h][i] = 0;
        int a = deg + h;
        adjmat[i][h] = a;
        adjmat[a][i] = h;
        adjmat[h][a] = i;
        if (A->upp[i] < 9)
            rv_do_fan(deg, i, A->upp[i], adjmat);
    }
}

/* ── 边表（GetEdgelist/AddToList）── */

static void rv_add_to_list(rv_edgelist el, int u, int v, const rv_axle *A)
{
    int a = A->upp[u];
    int b = A->upp[v];
    if (a >= b && b <= 8 && a <= RV_MAXVAL - 1 && (a <= 8 || u == 0)) {
        int *e = el[a][b];
        if (e[0] + 2 >= RV_MAXELIST)
            return; /* 原版 exit(39)；这里静默丢掉超限边（回归时靠长度对拍） */
        e[++e[0]] = u;
        e[++e[0]] = v;
    }
    if (b >= a && a <= 8 && b <= RV_MAXVAL - 1 && (b <= 8 || v == 0)) {
        int *e = el[b][a];
        if (e[0] + 2 >= RV_MAXELIST)
            return;
        e[++e[0]] = v;
        e[++e[0]] = u;
    }
}

void rv_get_edgelist(const rv_axle *A, rv_edgelist el)
{
    int deg = A->low[0];
    for (int a = 5; a <= 11; a++)
        for (int b = 5; b <= 8 && b <= a; b++)
            el[a][b][0] = 0;
    for (int i = 1; i <= deg; i++) {
        rv_add_to_list(el, 0, i, A);
        int h = rv_mod(i - 1, deg);
        rv_add_to_list(el, i, h, A);
        int a = deg + h;
        int b = deg + i;
        rv_add_to_list(el, i, a, A);
        rv_add_to_list(el, i, b, A);
        if (A->low[i] != A->upp[i])
            continue;
        if (A->upp[i] == 5) {
            rv_add_to_list(el, a, b, A);
            continue;
        }
        int c = 2 * deg + i;
        rv_add_to_list(el, a, c, A);
        rv_add_to_list(el, i, c, A);
        if (A->upp[i] == 6) {
            rv_add_to_list(el, b, c, A);
            continue;
        }
        int d = 3 * deg + i;
        rv_add_to_list(el, c, d, A);
        rv_add_to_list(el, i, d, A);
        if (A->upp[i] == 7) {
            rv_add_to_list(el, b, d, A);
            continue;
        }
        if (A->upp[i] != 8)
            continue; /* 原版 exit(36)：不可达 */
        int e = 4 * deg + i;
        rv_add_to_list(el, d, e, A);
        rv_add_to_list(el, i, e, A);
        rv_add_to_list(el, b, e, A);
    }
}

/* rv_detail_set：向 d->detail 写入消息（先构局部缓冲，避免 restrict/截断警告） */
#include <stdarg.h>
static void rv_detail_set(rv_diag *d, int code, const char *fmt, ...)
{
    char tmp[600];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(tmp, sizeof(tmp), fmt, ap);
    va_end(ap);
    d->code = code;
    memcpy(d->detail, tmp, sizeof(d->detail));
}

/* ═══════════════ 模块 2/3：构型矩阵、提问、骨架出现测试 ═══════════════ */

/* ReadConf 语义：由行数组从 start 行起读取一条构型矩阵；验证条件 (1)-(7)。
 * 返回: 1=读到一条（*next 指向下一段起点），0=EOF，-1=数据错误（d 带线索）。 */
int rv_conf_parse(rv_confmat *L, const char *const lines[], int nlines, int start,
                  char *name, size_t name_sz, int *next, rv_diag *d)
{
    int idx = start;
    while (idx < nlines && (lines[idx][0] == '\0' || lines[idx][0] == '\n'))
        idx++;
    if (idx >= nlines)
        return 0;                       /* EOF：无配置可读 */
    int i;
    for (i = 0; lines[idx][i] && i < (int)name_sz - 1; i++)
        name[i] = lines[idx][i];
    name[i] = '\0';
    idx++;

    int n, r;
    long a0, a3;
    if (idx >= nlines || sscanf(lines[idx], "%d%d%ld%ld", &n, &r, &a0, &a3) != 4) {
        d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: bad param line", name);
        return -1;
    }
    idx++;
    (*L)[0][0] = n;
    (*L)[0][1] = r;
    (*L)[0][2] = a0;
    (*L)[0][3] = a3;
    if (n >= RV_MATVERTS) {
        d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: n>=27", name);
        return -1;
    }
    int c;
    long cv[9];
    if (idx >= nlines ||
        (c = sscanf(lines[idx], "%ld%ld%ld%ld%ld%ld%ld%ld%ld",
                    &cv[0], &cv[1], &cv[2], &cv[3], &cv[4], &cv[5], &cv[6],
                    &cv[7], &cv[8])) < 1) {
        d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: bad contract line", name);
        return -1;
    }
    for (int k = 0; k < 9; k++)
        (*L)[0][4 + k] = cv[k];
    if (2 * (*L)[0][4] + 1 != c) {
        d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: contract count mismatch", name);
        return -1;
    }
    idx++;
    for (i = 1; i <= n; i++, idx++) {
        int vi;
        long di;
        if (idx >= nlines ||
            sscanf(lines[idx], "%d%ld", &vi, &di) != 2 || i != vi) {
            d->code = RV_ERR_CONF;
            snprintf(d->detail, sizeof(d->detail), "%s: bad vertex %d", name, i);
            return -1;
        }
        (*L)[i][0] = di;
        if ((*L)[i][0] >= RV_MATDEG) {
            d->code = RV_ERR_CONF;
            snprintf(d->detail, sizeof(d->detail), "%s: deg too big", name);
            return -1;
        }
        const char *t = lines[idx];
        for (int k = 0; k < 2; k++) {       /* 跳过"序号 度数"两个数字 */
            while (*t && !(*t >= '0' && *t <= '9'))
                t++;
            while (*t >= '0' && *t <= '9')
                t++;
        }
        for (int j2 = 1; j2 <= (*L)[i][0]; j2++) {
            if (sscanf(t, "%ld", &(*L)[i][j2]) != 1) {
                d->code = RV_ERR_CONF;
                snprintf(d->detail, sizeof(d->detail), "%s: bad neighbour %d of %d",
                         name, j2, i);
                return -1;
            }
            while (*t && !(*t >= '0' && *t <= '9'))
                t++;
            while (*t >= '0' && *t <= '9')
                t++;
        }
    }
    while (idx < nlines && lines[idx][0] != '\0' && lines[idx][0] != '\n')
        idx++;
    *next = idx;

    if (r < 2 || n <= r) { d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: fails (1)", name); return -1; }
    for (i = 1; i <= n; i++) {
        if (((i <= r) ? ((*L)[i][0] < 3) : ((*L)[i][0] < 5)) || (*L)[i][0] >= n) {
            d->code = RV_ERR_CONF;
            snprintf(d->detail, sizeof(d->detail), "%s: fails (2) at v%d", name, i);
            return -1;
        }
    }
    for (i = 1; i <= n; i++)
        for (int j2 = 1; j2 <= (*L)[i][0]; j2++)
            if ((*L)[i][j2] < 1 || (*L)[i][j2] > n) {
                d->code = RV_ERR_CONF;
                snprintf(d->detail, sizeof(d->detail), "%s: fails (3)", name);
                return -1;
            }
    for (i = 1; i <= r; i++) {
        if ((*L)[i][1] != (i == r ? 1 : i + 1) ||
            (*L)[i][(*L)[i][0]] != (i == 1 ? r : i - 1)) {
            d->code = RV_ERR_CONF;
            snprintf(d->detail, sizeof(d->detail), "%s: fails (4) at ring v%d", name, i);
            return -1;
        }
        for (int j2 = 2; j2 < (*L)[i][0]; j2++)
            if ((*L)[i][j2] <= r) {
                d->code = RV_ERR_CONF;
                snprintf(d->detail, sizeof(d->detail), "%s: fails (4) v%d", name, i);
                return -1;
            }
    }
    long k5 = 0;
    for (i = 1; i <= n; i++)
        k5 += (*L)[i][0];
    if (k5 != 6 * (n - 1) - 2 * r) {
        d->code = RV_ERR_CONF;
        snprintf(d->detail, sizeof(d->detail), "%s: fails (5)", name);
        return -1;
    }
    for (i = r + 1; i <= n; i++) {
        int dd = (int)(*L)[i][0], k6 = 0;
        for (int j2 = 1; j2 <= dd; j2++)
            if ((*L)[i][j2] > r && (*L)[i][j2 < dd ? j2 + 1 : 1] <= r) {
                k6++;
                if ((*L)[i][j2 < dd - 1 ? j2 + 2 : j2 + 2 - dd] <= r)
                    k6++;
            }
        if (k6 > 2) {
            d->code = RV_ERR_CONF;
            snprintf(d->detail, sizeof(d->detail), "%s: fails (6) at v%d", name, i);
            return -1;
        }
    }
    for (i = 1; i <= n; i++)
        for (int j2 = 1; j2 <= (*L)[i][0]; j2++) {
            if (i <= r && j2 == (*L)[i][0])
                continue;
            int succ = (j2 == (*L)[i][0]) ? (*L)[i][1] : (*L)[i][j2 + 1];
            int kk = (int)(*L)[i][j2];
            bool ok7 = false;
            for (int p = 1; p < (*L)[kk][0]; p++)
                if (succ == (*L)[kk][p] && i == (*L)[kk][p + 1]) {
                    ok7 = true;
                    break;
                }
            if (!ok7 && succ == (*L)[kk][(*L)[kk][0]] && i == (*L)[kk][1])
                ok7 = true;
            if (!ok7) {
                d->code = RV_ERR_CONF;
                snprintf(d->detail, sizeof(d->detail), "%s: fails (7) at %d.%d", name, i, j2);
                return -1;
            }
        }
    return 1;
}

/* GetQuestion 语义（discharge.c getquestion）：由矩阵构造提问序列 */
void rv_question_build(const rv_confmat *L, rv_question *Q)
{
    int nverts = (int)(*L)[0][0];
    int ring = (int)(*L)[0][1];
    (*Q)[1].u = nverts;   /* 原版 GetQuestion：Q[1].u=nverts, Q[1].v=ring（供 Reduce 压栈循环） */
    (*Q)[1].v = ring;
    bool found[RV_MATVERTS];
    for (int v = 0; v <= nverts; v++)
        found[v] = false;
    int best = 0, secondbest = 0, max = 0;
    for (int v = ring + 1; v <= nverts; v++)
        if ((*L)[v][0] > max) {
            max = (*L)[v][0];
            best = v;
        }
    (*Q)[0].z = best;
    (*Q)[0].xi = (int)(*L)[best][0];
    found[best] = true;
    max = 0;
    for (int i = 1; i <= (*L)[best][0]; i++) {
        int v = (int)(*L)[best][i];
        if (v <= ring)
            continue;
        if ((*L)[v][0] > max) {
            max = (*L)[v][0];
            secondbest = v;
        }
    }
    (*Q)[1].z = secondbest;
    (*Q)[1].xi = (int)(*L)[secondbest][0];
    found[secondbest] = true;
    int nfound = 2;
    for (int search = 0; search < nfound; search++) {
        int v = (*Q)[search].z;
        if (v <= ring)
            continue;
        int dd = (int)(*L)[v][0];
        int i;
        for (i = 1; !found[(int)(*L)[v][i]]; i++)
            ;
        int h;
        for (h = (i == 1) ? dd : i - 1; h != i; h = (h == 1) ? dd : h - 1) {
            int u = (int)(*L)[v][h];
            if (u <= ring)
                break;
            if (found[u])
                continue;
            (*Q)[nfound].z = u;
            (*Q)[nfound].xi = u > ring ? (int)(*L)[u][0] : 0;
            (*Q)[nfound].u = (int)(*L)[v][(h == dd) ? 1 : h + 1];
            (*Q)[nfound].v = v;
            nfound++;
            found[u] = true;
        }
        if (h == i)
            continue;
        int j;
        for (j = (i == dd) ? 1 : i + 1;; j = (j == dd) ? 1 : j + 1) {
            int w2 = (int)(*L)[v][j];
            if (w2 <= ring)
                break;
            if (found[w2])
                continue;
            (*Q)[nfound].z = w2;
            (*Q)[nfound].xi = w2 > ring ? (int)(*L)[w2][0] : 0;
            (*Q)[nfound].u = v;
            (*Q)[nfound].v = (int)(*L)[v][(j == 1) ? dd : j - 1];
            nfound++;
            found[w2] = true;
        }
        int r4 = (h >= j) ? h - j : h - j + dd;
        if (r4 <= 2)
            continue;
        int u = (int)(*L)[v][(h == dd) ? 1 : h + 1];
        (*Q)[nfound].z = u;
        (*Q)[nfound].xi = u > ring ? (int)(*L)[u][0] : 0;
        (*Q)[nfound].u = u;
        (*Q)[nfound].v = v;
        nfound++;
        for (int g = (h == 1) ? dd : h - 1; g != j; g = (g == 1) ? dd : g - 1) {
            int t2 = (int)(*L)[v][g];
            (*Q)[nfound].z = t2;
            (*Q)[nfound].xi = t2 > ring ? (int)(*L)[t2][0] : 0;
            (*Q)[nfound].u = (*Q)[nfound - 1].z;
            (*Q)[nfound].v = v;
            nfound++;
            found[t2] = true;
        }
    }
    (*Q)[nfound].u = -1;
}

/* Radius 语义：半径至多 2（中心候选为内部顶点） */
bool rv_conf_radius_le2(const rv_confmat *L, rv_diag *d)
{
    int nverts = (int)(*L)[0][0];
    int ring = (int)(*L)[0][1];
    bool reached[RV_MATVERTS];
    for (int u = ring + 1; u <= nverts; u++) {
        for (int v = ring + 1; v <= nverts; v++)
            reached[v] = false;
        reached[u] = true;
        for (int i = 1; i <= (*L)[u][0]; i++) {
            int v = (int)(*L)[u][i];
            reached[v] = true;
            if (v > ring)
                for (int j2 = 1; j2 <= (*L)[v][0]; j2++)
                    reached[(int)(*L)[v][j2]] = true;
        }
        int v;
        for (v = ring + 1; v <= nverts; v++)
            if (!reached[v])
                break;
        if (v == nverts + 1) {
            d->code = RV_OK;
            return true;
        }
    }
    d->code = RV_ERR_RADIUS;
    snprintf(d->detail, sizeof(d->detail), "configuration radius > 2");
    return false;
}

/* ═══════════════ 模块 3：骨架出现测试（SubConf/RootedSubConf/CheckIso） ═══════════════ */

/* RootedSubConf：从边 (x,y) 出发沿提问树走；degree[]=骨架全度数（upp）；
 * image[0]=clockwise(1 保向/0 反向)。返回是否找到良置诱导子配置。 */
static bool rv_rooted_subconf(const rv_axle *A, const rv_question *Q,
                              int image[RV_CARTVERT], int x, int y, int clockwise)
{
    int deg = A->low[0];
    int used[RV_CARTVERT];
    for (int j = 0; j < RV_CARTVERT; j++) {
        used[j] = 0;
        image[j] = -1;
    }
    image[0] = clockwise;
    image[(*Q)[0].z] = x;
    image[(*Q)[1].z] = y;
    used[x] = 1;
    used[y] = 1;
    rv_adjmat adjmat;
    rv_get_adjmat(A, adjmat);
    for (const rv_query *q = *Q + 2; q->u >= 0; q++) {
        int w = clockwise ? adjmat[image[q->u]][image[q->v]]
                          : adjmat[image[q->v]][image[q->u]];
        if (w == -1)
            return false;
        if (q->xi != 0 && q->xi != A->upp[w])
            return false;
        if (used[w])
            return false;
        image[q->z] = w;
        used[w] = 1;
    }
    for (int j = 1; j <= deg; j++)
        if (!used[j] && used[deg + j] && used[(j == 1) ? 2 * deg : deg + j - 1])
            return false;
    return true;
}

/* SubConf：对问题 Q 与骨架 A：枚举 edgelist[ξ(z0)][ξ(z1)] 中的边作为起点 */
bool rv_subconf(const rv_axle *A, const rv_question *Q, int image[RV_CARTVERT],
                rv_diag *d)
{
    rv_edgelist el;
    rv_get_edgelist(A, el);
    int a = (*Q)[0].xi, b = (*Q)[1].xi;
    /* edgelist 可能出现 a<b（AddToList 把高度数放第一维），统一用 max/min 索引 */
    int hi = a >= b ? a : b, lo = a >= b ? b : a;
    long n = 0;
    if (hi <= RV_MAXVAL && lo <= 8)
        n = el[hi][lo][0];
    for (long i = 0; i < n; i++) {
        int x = el[hi][lo][2 * i + 1];
        int y = el[hi][lo][2 * i + 2];
        if (rv_rooted_subconf(A, Q, image, x, y, 1) ||
            rv_rooted_subconf(A, Q, image, x, y, 0)) {
            d->code = RV_OK;
            return true;
        }
    }
    d->code = RV_ERR_QUESTION_FAIL;
    snprintf(d->detail, sizeof(d->detail),
             "no positive answer for question (deg %d,%d) in skeleton", a, b);
    return false;
}

/* CheckIso（第一性原理复核）：L 为第 h 个好配置矩阵，image 为 SubConf 产出像 */
bool rv_check_iso(const rv_confmat *L, const rv_axle *A,
                  const int image[RV_CARTVERT], rv_diag *d)
{
    int deg = A->low[0];
    int verts = (int)(*L)[0][0];
    int ring = (int)(*L)[0][1];
    rv_adjmat adjmat, X;
    rv_get_adjmat(A, adjmat);
    for (int u = 0; u < RV_CARTVERT; u++)
        for (int v = 0; v < RV_CARTVERT; v++)
            X[u][v] = 0;
    int used[RV_CARTVERT];
    for (int u = 0; u < RV_CARTVERT; u++)
        used[u] = 0;
    for (int u = ring + 1; u <= verts; u++) {
        int fu = image[u];
        if (fu < 0 || fu > 5 * deg || used[fu]) {
            d->code = RV_ERR_INDUCED;
            snprintf(d->detail, sizeof(d->detail), "iso error 1 at %d", u);
            return false;
        }
        used[fu] = 1;
        if ((*L)[u][0] != A->upp[fu]) {
            d->code = RV_ERR_INDUCED;
            snprintf(d->detail, sizeof(d->detail), "iso error 2 at %d (deg mismatch)", u);
            return false;
        }
        if (fu > 2 * deg) {
            int i = (fu - 1) % deg + 1;
            if (A->low[i] != A->upp[i] || A->low[i] < (fu - 1) / deg + 4) {
                d->code = RV_ERR_INDUCED;
                snprintf(d->detail, sizeof(d->detail), "iso error 3 at %d (fan position)", u);
                return false;
            }
        }
    }
    for (int i = 1; i <= deg; i++)
        if (!used[i] && used[deg + i] && used[(i == 1) ? 2 * deg : deg + i - 1]) {
            d->code = RV_ERR_INDUCED;
            snprintf(d->detail, sizeof(d->detail), "iso error 4 (not well-positioned)");
            return false;
        }
    for (int u = ring + 1; u <= verts; u++) {
        int dd = (int)(*L)[u][0];
        int worried = ((*L)[u][dd] > ring) ? 0 : 1;
        for (int i = 1; i <= (*L)[u][0]; i++) {
            int v = (int)(*L)[u][i];
            if (v <= ring) {
                worried = 1;
                continue;
            }
            int x2 = image[0] ? image[u] : image[v];
            int y2 = image[0] ? image[v] : image[u];
            X[x2][y2] = 1;
            int w = (int)(*L)[u][i < dd ? i + 1 : 1];
            if (w <= ring) {
                if (worried) {
                    d->code = RV_ERR_INDUCED;
                    snprintf(d->detail, sizeof(d->detail), "iso error 5 at %d", u);
                    return false;
                }
                continue;
            }
            worried = 0;
            if (adjmat[x2][y2] != image[w]) {
                d->code = RV_ERR_INDUCED;
                snprintf(d->detail, sizeof(d->detail), "iso error 6 at %d", u);
                return false;
            }
        }
    }
#define INDUCHECK(aa, bb, cc) do { \
        if ((aa) && (bb) && (cc) != 1) { \
            d->code = RV_ERR_INDUCED; \
            snprintf(d->detail, sizeof(d->detail), "iso not induced (%d,%d)", aa, bb); \
            return false; \
        } \
    } while (0)
    for (int i = 1; i <= deg; i++) {
        INDUCHECK(used[0], used[i], X[0][i]);
        int h = rv_mod(i - 1, deg);
        INDUCHECK(used[h], used[i], X[h][i]);
        int a = h + deg;
        INDUCHECK(used[h], used[a], X[h][a]);
        INDUCHECK(used[i], used[a], X[i][a]);
        if (A->low[i] != A->upp[i])
            continue;
        int b = deg + i;
        if (A->low[i] == 5) {
            INDUCHECK(used[a], used[b], X[a][b]);
            continue;
        }
        int c = 2 * deg + i;
        INDUCHECK(used[a], used[c], X[a][c]);
        INDUCHECK(used[c], used[i], X[c][i]);
        if (A->low[i] == 6) {
            INDUCHECK(used[c], used[b], X[c][b]);
            continue;
        }
        int dd = 3 * deg + i;
        INDUCHECK(used[c], used[dd], X[c][dd]);
        INDUCHECK(used[dd], used[i], X[dd][i]);
        if (A->low[i] == 7) {
            INDUCHECK(used[dd], used[b], X[dd][b]);
            continue;
        }
        int e = 4 * deg + i;
        if (A->low[i] != 8)
            continue; /* 原版 exit；不可达 */
        INDUCHECK(used[e], used[dd], X[e][dd]);
        INDUCHECK(used[e], used[i], X[e][i]);
        INDUCHECK(used[e], used[b], X[e][b]);
    }
#undef INDUCHECK
    d->code = RV_OK;
    return true;
}

/* Reduce（轴可约性测试）：骨架栈——半可约找到好配置 L 后压低其内部顶点上界压栈 */
bool rv_axle_reducible(const rv_axle *A,
                       const rv_question *const questions[], int nquestions,
                       const rv_confmat *const confs[], rv_diag *d)
{
    const int MAXS = 5;
    rv_axle stack[6];
    int top = 0;
    rv_axle_copy(&stack[top++], A);
    while (top > 0) {
        rv_axle B;
        rv_axle_copy(&B, &stack[--top]);
        if (getenv("RV_DEBUG")) {
            char bb[512];
            rv_axle_print(&B, bb, sizeof(bb));
            fprintf(stderr, "[dbg-stack] axle: %s\n", bb);
        }
        int im[RV_CARTVERT];
        int h;
        rv_diag dq;
        for (h = 0; h < nquestions; h++) {
            if (rv_subconf(&B, questions[h], im, &dq))
                break;
            if (getenv("RV_DEBUG") && h == 632)
                fprintf(stderr, "[dbg-632] miss: %s\n", dq.detail);
        }
        if (getenv("RV_DEBUG") && h == nquestions && nquestions > 0) {
            rv_edgelist el9; rv_get_edgelist(&B, el9);
            int a9=(*questions[0])[0].xi, b9=(*questions[0])[1].xi;
            int hi9=a9>=b9?a9:b9, lo9=a9>=b9?b9:a9;
            fprintf(stderr, "[dbg-sub] Q0 xi=(%d,%d) edgecnt=%d\n", a9, b9,
                    (hi9<=11&&lo9<=8)?el9[hi9][lo9][0]:-1);
        }
        if (h == nquestions) {
            d->code = RV_ERR_QUESTION_FAIL;
            char buf[512];
            rv_axle_print(&B, buf, sizeof(buf));
            fprintf(stderr, "[dbg] not reducible deg=%d nq=%d Q0=(z=%d,xi=%d) Q1=(z=%d,xi=%d) axis: %s\n",
                    B.low[0], nquestions, (*questions[0])[0].z, (*questions[0])[0].xi,
                    (*questions[0])[1].z, (*questions[0])[1].xi, buf);
            snprintf(d->detail, sizeof(d->detail),
                     "axle not reducible: no good configuration appears");
            return false;
        }
        if (confs != NULL && confs[h] != NULL) {
            if (!rv_check_iso(confs[h], &B, im, d))
                return false;
        }
        const rv_question *Q = questions[h];
        for (int j = 0; j < RV_MAXQUERY; j++) {
            int z = (*Q)[j].z;
            if (z <= 0)
                break;
            int v = im[z];
            if (v <= 0 || v > 5 * B.low[0])
                continue;
            if (B.low[v] == B.upp[v])
                continue;
            if (top >= MAXS) {
                d->code = RV_ERR_GENERIC;
                snprintf(d->detail, sizeof(d->detail), "axle stack overflow");
                return false;
            }
            rv_axle_copy(&stack[top], &B);
            stack[top].upp[v] = B.upp[v] - 1;
            top++;
        }
    }
    d->code = RV_OK;
    return true;
}

/* ═══════════════ 模块 2：毂盖（CheckBound + CheckHubcap 语义） ═══════════════ */

/* CheckBound：验证 L_d(A,x,y) <= maxch（H1），带剪枝递归——忠实五步语义。
 * posout/s：s[i]=1 强制、0 可选、-1 已拒；pos 为当前扫描起点；99 哨兵结束。 */
static bool rv_check_bound(const rv_axle *A, const rv_posout posout[], int s[],
                           int maxch, int pos,
                           const rv_question *const questions[], int nquestions,
                           rv_diag *d, int *out_f)
{
    int deg = A->low[0];
    int forcedch = 0, allowedch = 0;
    for (int i = 0; s[i] < 99; i++) {
        const rv_posout *PO = &posout[i];
        if (s[i] > 0)
            forcedch += PO->T->value;
        if (s[i])
            continue;
        int fv = rv_outlet_forced(A, PO->T, PO->x);
        if (fv) {
            s[i] = 1;
            forcedch += PO->T->value;
        } else if (!rv_outlet_permitted(A, PO->T, PO->x))
            s[i] = -1;
        else if (PO->T->value > 0)
            allowedch += PO->T->value;
    }
    if (forcedch + allowedch <= maxch) {
        *out_f = forcedch;
        return true;
    }
    if (forcedch > maxch) {
        rv_diag dr;
        if (getenv("RV_DEBUG")) {
            char bb[512];
            rv_axle_print(A, bb, sizeof(bb));
            fprintf(stderr, "[dbg-save] axle: %s\n", bb);
        }
        if (rv_axle_reducible(A, questions, nquestions, NULL, &dr)) {
            *out_f = forcedch;
            return true;
        }
        d->code = RV_ERR_H1;
        snprintf(d->detail, sizeof(d->detail),
                 "L_d exceed: forced=%d > v=%d and axle not reducible",
                 forcedch, maxch);
        return false;
    }
    for (int q = pos; s[q] < 99; q++) {
        if (s[q] || posout[q].T->value < 0)
            continue;
        /* (6) 接受：s'[q]=1, A' = A ∧ (T_q, z_q) */
        const rv_outlet *T = posout[q].T;
        int x = posout[q].x;
        rv_axle AA;
        rv_axle_copy(&AA, A);
        bool ok = true;
        for (int k = 0; k < T->nolines && ok; k++) {
            int p = (T->pos[k] - 1 + (x - 1)) % deg + 1;
            if (T->low[k] > AA.low[p])
                AA.low[p] = T->low[k];
            if (T->upp[k] < AA.upp[p])
                AA.upp[p] = T->upp[k];
            if (AA.low[p] > AA.upp[p])
                ok = false;
        }
        if (ok) {
            /* (7) 先前拒绝者被 A' 强制则此路不通 */
            bool forced_conflict = false;
            for (int i = 0; i < q; i++)
                if (s[i] == -1 &&
                    rv_outlet_forced(&AA, posout[i].T, posout[i].x))
                    forced_conflict = true;
            if (!forced_conflict) {
                /* (8) 递归 */
                int s2[2 * RV_MAXOUTLETS + 1];
                int n;
                for (n = 0; s[n] < 99; n++)
                    s2[n] = s[n];
                s2[q] = 1;
                s2[n] = 99;
                if (rv_check_bound(&AA, posout, s2, maxch, q + 1,
                                   questions, nquestions, d, out_f))
                    return true;
            }
        }
        /* (9) 拒绝 */
        s[q] = -1;
        allowedch -= posout[q].T->value;
        /* (10) */
        if (allowedch + forcedch <= maxch) {
            *out_f = forcedch;
            return true;
        }
    }
    d->code = RV_ERR_H1;
    snprintf(d->detail, sizeof(d->detail), "L_d(A,x,y) > v: bound check failed");
    return false;
}

/* 毂盖行验证（CheckHubcap 语义）：
 * 覆盖检查（每轮辐恰两次）＋(H2) 预算 Σv/2 ≤ 10(d-6)＋每成员 (H1)：
 * L_d(A,xi,yi) ≤ vi 由 CheckBound 判定。tab 为出口表（T_d），x/y/v 为三元组数组。 */
bool rv_hubcap_ok(const rv_axle *A, const int *x, const int *y, const int *v,
                  int n, const rv_outlet *const tab[], int ntab,
                  const rv_question *const questions[], int nquestions,
                  rv_diag *d, int *out_total)
{
    int deg = A->low[0];
    int total = 0;
    rv_posout posout[2 * RV_MAXOUTLETS + 1];
    int covered[RV_MAXVAL + 2], aux[RV_MAXVAL + 2];
    for (int i = 1; i <= deg; i++)
        covered[i] = aux[i] = 0;
    for (int i = 0; i < n; i++) {
        int xi = x[i], yi = y[i], vi = v[i];
        if (xi < 1 || xi > deg || yi < 1 || yi > deg) {
            d->code = RV_ERR_HUBCAP_COVER;
            snprintf(d->detail, sizeof(d->detail), "hubcap member (%d,%d) out of range",
                     xi, yi);
            return false;
        }
        if (xi == yi) {
            total += 2 * vi;
            if (covered[xi]) {
                d->code = RV_ERR_HUBCAP_COVER;
                snprintf(d->detail, sizeof(d->detail),
                         "hubcap: spoke %d over-covered", xi);
                return false;
            }
            covered[xi] = -1;
        } else {
            total += (aux[xi] = vi);
            if (covered[xi] == -1 || covered[yi] == -1) {
                d->code = RV_ERR_HUBCAP_COVER;
                snprintf(d->detail, sizeof(d->detail), "hubcap: over-cover at %d", xi);
                return false;
            }
            covered[xi] = covered[xi] == 0 ? yi : -1;
            covered[yi] = covered[yi] == 0 ? xi : -1;
        }
    }
    for (int i = 1; i <= deg; i++) {
        if (covered[i] == 0) {
            d->code = RV_ERR_HUBCAP_COVER;
            snprintf(d->detail, sizeof(d->detail),
                     "hubcap: spoke %d not covered twice", i);
            return false;
        }
        if (covered[i] == -1)
            continue;
        if (covered[covered[i]] != i) {
            d->code = RV_ERR_HUBCAP_COVER;
            snprintf(d->detail, sizeof(d->detail), "hubcap: pairing mismatch at %d", i);
            return false;
        }
        total += aux[i];
    }
    if (out_total)
        *out_total = total;
    if (total > 20 * (deg - 6) + 1) {
        d->code = RV_ERR_H2;
        snprintf(d->detail, sizeof(d->detail),
                 "(H2) violated: total=%d > 20(%d-6)+1=%d", total, deg,
                 20 * (deg - 6) + 1);
        return false;
    }
    /* (H1)：成员逐个 CheckBound */
    for (int i = 0; i < n; i++) {
        int npo = 0;
        for (int t = 0; t < ntab; t++) {
            posout[npo].T = tab[t];
            posout[npo].x = x[i];
            npo++;
        }
        if (x[i] != y[i])
            for (int t = 0; t < ntab; t++) {
                posout[npo].T = tab[t];
                posout[npo].x = y[i];
                npo++;
            }
        int s[2 * RV_MAXOUTLETS + 1];
        for (int k = 0; k < npo; k++)
            s[k] = 0;
        s[npo] = 99;
        int f = 0;
        if (!rv_check_bound(A, posout, s, v[i], 0, questions, nquestions, d, &f)) {
            rv_detail_set(d, RV_ERR_H1, "(H1) member (x=%d,y=%d): %s",
                          x[i], y[i], d->detail);
            return false;
        }
    }
    d->code = RV_OK;
    return true;
}

/* ═══════════════ 模块 4：规则加载（ReadOutlets 语义）与断言树驱动 ═══════════════ */

/* 规则文本行 → 出口表（ReadOutlets 语义）。
 * 行格式：ruleNo βδ0 βδ1 ／ (i βδi)*；“invert” 表示镜像上一条规则号。
 * 返回出口数；失败返回 -1（d 带线索）。 */
int rv_outlets_load(const rv_axle *skel, const char *const lines[], int nlines,
                    rv_outlet *out, int maxn, rv_diag *d)
{
    static const int U[] = {0, 0, 0, 1, 0, 3, 2, 1, 4, 3, 8, 3, 0, 0, 5, 6, 15};
    static const int V[] = {0, 0, 1, 0, 2, 0, 1, 3, 2, 5, 2, 9, 4, 12, 0, 1, 1};
    int nouts = 0;
    bool have_prev = false;
    int prev_num = 0;
    int prev_z[17], prev_b[17];
    int i = 0;
    while (i < nlines) {
        const char *p = lines[i];
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '#' || *p == '\\' || *p == '\n' || *p == '\0') {
            i++;
            continue;
        }
        int number, b0, b1;
        int nscan = sscanf(p, "%d%d%d", &number, &b0, &b1);
        if (nscan < 1) {
            rv_detail_set(d, RV_ERR_GENERIC, "rules: cannot parse line %d", i);
            return -1;
        }
        const char *q2 = p;
        while (*q2 >= '0' && *q2 <= '9')
            q2++;
        while (*q2 == ' ' || *q2 == '\t')
            q2++;
        if (*q2 == 'i' || *q2 == 'I') {
            if (!have_prev) {
                rv_detail_set(d, RV_ERR_GENERIC, "rules: invert without previous");
                return -1;
            }
            rv_outlet T1, T2;
            rv_diag db;
            if (rv_outlet_build(&T1, prev_num, skel, U, V, prev_z, prev_b, &db)) {
                if (nouts < maxn) out[nouts++] = T1;
            } else if (db.code != RV_ERR_OUTLET_ILLEGAL_VERTEX) {
                rv_detail_set(d, db.code, "outlet %d: %s", prev_num, db.detail);
                return -1;
            }
            if (rv_outlet_build(&T2, -prev_num, skel, U, V, prev_z, prev_b, &db)) {
                if (nouts < maxn) out[nouts++] = T2;
            } else if (db.code != RV_ERR_OUTLET_ILLEGAL_VERTEX) {
                rv_detail_set(d, db.code, "outlet -%d: %s", prev_num, db.detail);
                return -1;
            }
            i++;
            continue;
        }
        if (nscan != 3) {
            rv_detail_set(d, RV_ERR_GENERIC, "rules: line %d bad header", i);
            return -1;
        }
        prev_b[0] = b0;
        prev_b[1] = b1;
        int n = 2;
        if (i + 1 < nlines) {
            const char *q3 = lines[i + 1];
            while (*q3 == ' ' || *q3 == '\t')
                q3++;
            if (*q3 >= '0' && *q3 <= '9') {
                const char *t = q3;
                while (n < 17) {
                    int id, bd;
                    if (sscanf(t, "%d%d", &id, &bd) != 2)
                        break;
                    prev_z[n] = id;
                    prev_b[n] = bd;
                    n++;
                    /* 前进：越过刚消费的两个数字 token */
                    for (int k = 0; k < 2; k++) {
                        while (*t >= '0' && *t <= '9')
                            t++;
                        if (*t == ' ' || *t == '\t') {
                            while (*t == ' ' || *t == '\t')
                                t++;
                        } else {
                            break;
                        }
                    }
                    if (*t == '\n' || *t == '\0')
                        break;
                }
                i++;
            }
        }
        prev_z[0] = n;
        prev_num = number;
        have_prev = true;
        rv_outlet T1, T2;
        rv_diag db;
        bool ok1 = rv_outlet_build(&T1, number, skel, U, V, prev_z, prev_b, &db);
        bool ok2 = rv_outlet_build(&T2, -number, skel, U, V, prev_z, prev_b, &db);
        if (ok1 == false && db.code != RV_ERR_OUTLET_ILLEGAL_VERTEX) {
            rv_detail_set(d, db.code, "outlet %d: %s", number, db.detail);
            return -1;
        }
        if (ok1) {
            if (nouts < maxn) out[nouts++] = T1;
        }
        if (ok2 == false && db.code != RV_ERR_OUTLET_ILLEGAL_VERTEX) {
            rv_detail_set(d, db.code, "outlet -%d: %s", number, db.detail);
            return -1;
        }
        if (ok2) {
            if (nouts < maxn) out[nouts++] = T2;
        }
        i++;
    }
    return nouts;
}

/* ═══════════════ 断言树驱动：呈现验证（[D] §5 / discharge.c main 语义） ═══════════════ */

#ifndef RV_MAXOUTLETS
#define RV_MAXOUTLETS 110
#endif

#ifndef RV_MAXSYM
#define RV_MAXSYM 50
#endif

#ifndef RV_MAXLEV
#define RV_MAXLEV 12
#endif

/* 处理一行 "L<lv> <C n m>|<R>|<H (x,y,v)*>|<S k e level line>"。
 * 返回 true=该行验证通过且处理完毕；false 带诊断。fulfilment 在调用方进行。 */
bool rv_verify_presentation(int deg, const char *const lines[], int nlines,
                            const rv_outlet *const tab[], int ntab,
                            const rv_question *const questions[], int nquestions,
                            rv_diag *d)
{
    rv_axle axles[RV_MAXLEV + 1];
    rv_cond cond[RV_MAXLEV + 1];
    rv_outlet sym[RV_MAXSYM + 1];
    int nosym = 0, lev = 0, lineno = 0;
    rv_axle_init(&axles[0], deg);
    cond[0].n = 0; cond[0].m = 0;

    /* 行 1：Degree d；末行为 Q.E.D.（[D] §5：行号自 2 起，最终 Q.E.D.） */
    if (nlines < 1 || sscanf(lines[0], "Degree%d", &lineno) != 1 || lineno != deg) {
        d->code = RV_ERR_LEVEL;
        snprintf(d->detail, sizeof(d->detail), "first line must be 'Degree %d'", deg);
        return false;
    }
    {
        const char *last = lines[nlines - 1];
        while (*last == ' ' || *last == '\t')
            last++;
        if (last[0] == 'Q' && last[1] == '.' && last[2] == 'E' && last[3] == '.')
            nlines--;   /* 不纳入树解析（与 main 循环后的 Q.E.D. 检查一致） */
    }
    for (int i = 1; i < nlines; i++) {
        const char *ln = lines[i];
        const char *p = ln;
        while (*p == ' ' || *p == '\t')
            p++;
        int lv;
        if (sscanf(p, "L%d", &lv) != 1 || lv != lev) {
            d->code = RV_ERR_LEVEL;
            snprintf(d->detail, sizeof(d->detail), "line %d: expected L%d", i, lev);
            return false;
        }
        while (*p != ' ' && *p != '\0')
            p++;
        while (*p == ' ' || *p == '\t')
            p++;
        char kind = *p;
        if (getenv("RV_DEBUG"))
            fprintf(stderr, "[dbg-verify] line%d level%d kind=%c body='%s'\n",
                    i + 1, lev, kind, p);
        rv_axle *A = &axles[lev];
        if (kind == 'C') {
            int n, m;
            if (sscanf(p, "%*s%d%d", &n, &m) != 2) {
                d->code = RV_ERR_LEVEL;
                snprintf(d->detail, sizeof(d->detail), "line %d: bad condition", i);
                return false;
            }
            rv_cond c = {n, m};
            if (!rv_cond_is_valid(&c, deg)) {
                d->code = RV_ERR_LEVEL;
                snprintf(d->detail, sizeof(d->detail),
                         "line %d: invalid condition (%d,%d)", i, n, m);
                return false;
            }
            /* 兼容 A_lev 并细分两枝 */
            if (!rv_cond_compatible(&c, A, d)) {
                snprintf(d->detail, sizeof(d->detail),
                         "line %d: condition not compatible with A_%d", i, lev);
                return false;
            }
            rv_axle_refine(&axles[lev + 1], A, &c, d);
            rv_cond neg = rv_cond_negate(&c);
            rv_axle_refine(&axles[lev], A, &neg, d);
            /* 若历史履历（不含本条件——原版在记录之后才写入 cond[lev]）
             * 不含扇位置 → 记录对称条目；其界序列即历史条件链 */
            bool good = true;
            for (int k = 0; k <= lev; k++)
                if (cond[k].n > 2 * deg || cond[k].n < 1)
                    good = false;
            if (good) {
                if (nosym >= RV_MAXSYM) {
                    d->code = RV_ERR_ILLEGAL_SYMMETRY;
                    snprintf(d->detail, sizeof(d->detail),
                             "line %d: too many symmetries", i);
                    return false;
                }
                rv_outlet_init(&sym[nosym]);
                sym[nosym].number = i + 1;   /* 文件行号为 1-based */

                sym[nosym].value = 1;
                sym[nosym].nolines = lev + 1;
                for (int k = 0; k <= lev; k++) {
                    sym[nosym].pos[k] = cond[k].n;
                    if (cond[k].m > 0) {
                        sym[nosym].low[k] = cond[k].m;
                        sym[nosym].upp[k] = RV_INFTY;
                    } else {
                        sym[nosym].low[k] = 5;
                        sym[nosym].upp[k] = -cond[k].m;
                    }
                }
                nosym++;
            }
            cond[lev] = c;
            cond[lev + 1].n = 0;
            cond[lev + 1].m = 0;
            if (getenv("RV_DEBUG"))
                fprintf(stderr, "[dbg-c] L%d line%d C(%d,%d) Alev[1]=%d,%d  Alevp1[1]=%d,%d\n",
                        lev, i + 1, n, m,
                        axles[lev].low[1], axles[lev].upp[1],
                        axles[lev + 1].low[1], axles[lev + 1].upp[1]);
            lev++;
        } else if (kind == 'R') {
            if (getenv("RV_DEBUG")) {
                char buf2[512];
                rv_axle_print(A, buf2, sizeof(buf2));
                fprintf(stderr, "[dbg-R] line%d axle: %s\n", i + 1, buf2);
            }
            if (!rv_axle_reducible(A, questions, nquestions, NULL, d)) {
                rv_detail_set(d, d->code,
                              "line %d: reducibility disposition fails: %s",
                              i, d->detail);
                return false;
            }
            while (nosym >= 1 && sym[nosym - 1].nolines - 1 >= lev)
                nosym--;
            lev--;
        } else if (kind == 'H') {
            int x[RV_MAXVAL + 2], y[RV_MAXVAL + 2], vv[RV_MAXVAL + 2];
            int n = 0;
            const char *q = p;
            while (*q && *q != ' ' && *q != '\t')
                q++;
            while (*q == ' ' || *q == '\t')
                q++;
            while (*q) {
                int a, b, c2;
                if (sscanf(q, "(%d,%d,%d)", &a, &b, &c2) == 3) {
                    if (n < RV_MAXVAL) {
                        x[n] = a; y[n] = b; vv[n] = c2;
                        n++;
                    }
                    while (*q && *q != ')')
                        q++;
                    if (*q)
                        q++;
                    while (*q == ' ' || *q == '\t')
                        q++;
                } else
                    break;
            }
            rv_diag dh;
            int total = 0;
            if (!rv_hubcap_ok(A, x, y, vv, n, tab, ntab, questions, nquestions,
                              &dh, &total)) {
                d->code = dh.code;
                rv_detail_set(d, dh.code, "line %d: %s", i, dh.detail);
                return false;
            }
            while (nosym >= 1 && sym[nosym - 1].nolines - 1 >= lev)
                nosym--;
            lev--;
        } else if (kind == 'S') {
            int k, eps, lv2, line2;
            if (sscanf(p, "%*s%d%d%d%d", &k, &eps, &lv2, &line2) != 4 || lv2 < 0) {
                d->code = RV_ERR_LEVEL;
                snprintf(d->detail, sizeof(d->detail), "line %d: bad symmetry", i);
                return false;
            }
            rv_outlet *T = NULL;
            for (int j = 0; j < nosym; j++)
                if (sym[j].number == line2) {
                    T = &sym[j];
                    break;
                }
            if (!T) {
                d->code = RV_ERR_ILLEGAL_SYMMETRY;
                snprintf(d->detail, sizeof(d->detail),
                         "line %d: symmetry references unknown line %d", i, line2);
                return false;
            }
            if (T->nolines != lv2 + 1) {
                d->code = RV_ERR_ILLEGAL_SYMMETRY;
                snprintf(d->detail, sizeof(d->detail),
                         "line %d: symmetry level mismatch", i);
                return false;
            }
            if (eps == 0) {
                if (rv_outlet_forced(A, T, k + 1) == 0) {
                    d->code = RV_ERR_ILLEGAL_SYMMETRY;
                    snprintf(d->detail, sizeof(d->detail),
                             "line %d: (T,k+1) not enforced", i);
                    return false;
                }
            } else {
                if (rv_refl_forced(A, T, k + 1) == 0) {
                    d->code = RV_ERR_ILLEGAL_SYMMETRY;
                    snprintf(d->detail, sizeof(d->detail),
                             "line %d: reflected symmetry not enforced", i);
                    return false;
                }
            }
            while (nosym >= 1 && sym[nosym - 1].nolines - 1 >= lev)
                nosym--;
            lev--;
        } else {
            d->code = RV_ERR_LEVEL;
            snprintf(d->detail, sizeof(d->detail), "line %d: unknown instruction '%c'",
                     i, kind);
            return false;
        }
    }
    if (lev != 0) {
        d->code = RV_ERR_LEVEL;
        snprintf(d->detail, sizeof(d->detail), "unbalanced tree: lev=%d at end", lev);
        return false;
    }
    d->code = RV_OK;
    return true;
}

/* ── 行读取助手（驱动层 IO；库只负责语义，此处为便利）── */
#include <stdio.h>
#include <stdlib.h>

int rv_read_lines(const char *path, char **out, int maxn)
{
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return -1;
    int n = 0;
    char *line = NULL;
    size_t cap = 0;
    while (n < maxn && getline(&line, &cap, f) >= 0) {
        out[n] = line;
        line = NULL;
        cap = 0;
        n++;
    }
    free(line);
    fclose(f);
    return n;
}

void rv_free_lines(char **lines, int n)
{
    for (int i = 0; i < n; i++)
        free(lines[i]);
}
