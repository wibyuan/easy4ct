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
#include "rsst_verify.h"

#include <stdio.h>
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
    rv_axle tmp;
    rv_axle_copy(&tmp, skel);
    rv_get_adjmat(&tmp, adjmat);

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
        /* 若位置是轮辐且界已固定，展开该轮辐的辐扇（更新骨架邻接表） */
        if (u <= deg && T->low[i] == T->upp[i]) {
            rv_axle tmp2;
            rv_axle_copy(&tmp2, skel);
            tmp2.low[u] = tmp2.upp[u] = T->low[i];
            rv_get_adjmat(&tmp2, adjmat);
        }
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
    if (a >= b && b <= 8 && a <= RV_MAXVAL && (a <= 8 || u == 0)) {
        int *e = el[a][b];
        if (e[0] + 2 >= RV_MAXELIST)
            return; /* 原版 exit(39)；这里静默丢掉超限边（回归时靠长度对拍） */
        e[++e[0]] = u;
        e[++e[0]] = v;
    }
    if (b >= a && a <= 8 && b <= RV_MAXVAL && (b <= 8 || v == 0)) {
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
    for (int a = 5; a <= RV_MAXVAL; a++)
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
