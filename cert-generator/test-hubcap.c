/* test-hubcap.c —— build_hubcap 的独立对拍：
 * 随机 L 矩阵上，DP 结果（total 与发射三元组）须一致，
 * 且与"枚举全部 匹配+环 覆盖"的暴力最小值相等。
 * 构建: gcc -std=c17 -O2 -Wall -Wextra -Werror test-hubcap.c -o test-hubcap
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INFTY 12
typedef struct { int x[12], y[12], v[12], ntri; } hubcap;

/* ↓↓↓ 与 gen.c 中 build_hubcap 逐字相同的实现（对拍基准） ↓↓↓ */
static int build_hubcap(int d, const int *mtx, hubcap *H, long *ptotal)
{
    static long dp[1 << 11];
    /* 回溯记录：cs=0/1 表示 环/配对；cj=主轮辐（源掩码最低未设置位），
     * ck=配对副轮辐。主轮辐不可在回溯时由 ctz(目标掩码) 推断——
     * 目标掩码的最低设置位来自源掩码已有的更低 位。 */
    static signed char cs[1 << 11], cj[1 << 11], ck[1 << 11];
    unsigned n = 1u << d;
    for (unsigned m = 0; m < n; m++) dp[m] = -1;
    dp[0] = 0;
    for (unsigned m = 0; m + 1 < n; m++) {
        if (dp[m] < 0) continue;
        int s = __builtin_ctz(~m);
        unsigned m1 = m | (1u << s);
        long c1 = dp[m] + mtx[s * d + s];          /* 环 */
        if (dp[m1] < 0 || c1 < dp[m1]) { dp[m1] = c1; cs[m1] = 0; cj[m1] = (signed char)s; }
        for (int t = s + 1; t < d; t++) {           /* 配对 */
            if (m & (1u << t)) continue;
            unsigned m2 = m1 | (1u << t);
            long c2 = dp[m] + mtx[s * d + t];
            if (dp[m2] < 0 || c2 < dp[m2]) { dp[m2] = c2; cs[m2] = 1; cj[m2] = (signed char)s; ck[m2] = (signed char)t; }
        }
    }
    if (dp[n - 1] < 0) return -1;
    *ptotal = 2 * dp[n - 1];
    if (*ptotal > 20L * (d - 6) + 1) return -1;     /* (H2) 预算 */
    H->ntri = 0;
    unsigned m = n - 1;
    while (m) {
        int s = cj[m];
        if (cs[m] == 0) {
            H->x[H->ntri] = s + 1; H->y[H->ntri] = s + 1;
            H->v[H->ntri] = mtx[s * d + s]; H->ntri++;
            m &= ~(1u << s);
        } else {
            int t = ck[m];
            H->x[H->ntri] = s + 1; H->y[H->ntri] = t + 1;
            H->v[H->ntri] = mtx[s * d + t]; H->ntri++;
            m &= ~((1u << s) | (1u << t));
        }
    }
    return 0;
}
/* ↑↑↑ 对拍基准结束 ↑↑↑ */

/* 暴力：递归枚举最低未覆盖轮辐的两种去向（环 / 配对任一未覆盖者） */
static long best;
static int B[11 * 11];

static void rec(unsigned used, int d, long cost)
{
    if (cost >= best) return;
    unsigned full = (1u << d) - 1;
    if (used == full) { best = cost; return; }
    int s = __builtin_ctz(~used);
    rec(used | (1u << s), d, cost + B[s * d + s]);
    for (int t = s + 1; t < d; t++)
        if (!(used & (1u << t)))
            rec(used | (1u << s) | (1u << t), d, cost + B[s * d + t]);
}

int main(void)
{
    srand(12345);
    for (int trial = 0; trial < 20000; trial++) {
        int d = 5 + rand() % 7;             /* 5..11 */
        int mtx[11 * 11];
        for (int i = 0; i < 11 * 11; i++) mtx[i] = 0;
        for (int i = 0; i < d * d; i++)
            mtx[i] = rand() % 9;            /* 0..8，含并列以压 tie-break */
        memcpy(B, mtx, sizeof(B));
        best = 1L << 30;
        rec(0, d, 0);
        hubcap H; long total = 0;
        int rc = build_hubcap(d, mtx, &H, &total);
        if (rc != 0) {
            /* 预算内无解须与暴力一致：2·best 超 (H2) 预算才允许拒绝 */
            if (2 * best > 20L * (d - 6) + 1) continue;
            printf("FAIL trial=%d: dp 拒绝但预算内有解 best=%ld\n", trial, best);
            return 1;
        }
        /* 一致性三查：
         * ①发射三元组逐字过一遍 rv CheckHubcap 的记账与结构检查（不 Error、
         *   total 与 *ptotal 相等）；
         * ②*ptotal == 2·家族暴力最优（匹配+环）；
         * ③rc==0 ⟹ 预算内；rc!=0 ⟹ 家族最优超预算。 */
        long sim_total = 0;
        int covered[13] = {0}, aux[13] = {0};
        int sim_err = 0;
        for (int i = 0; i < H.ntri && !sim_err; i++) {
            int x = H.x[i], y = H.y[i], v = H.v[i];
            if (x == y) {
                sim_total += 2 * v;
                if (covered[x]) sim_err = 1;
                covered[x] = -1;
            } else {
                if (covered[x] == -1 || covered[y] == -1) { sim_err = 1; break; }
                sim_total += (aux[x] = v);
                covered[x] = covered[x] == 0 ? y : -1;
                covered[y] = covered[y] == 0 ? x : -1;
            }
        }
        for (int i = 1; i <= d && !sim_err; i++) {
            if (covered[i] == 0) sim_err = 1;
            else if (covered[i] == -1) continue;
            else {
                if (covered[covered[i]] != i) sim_err = 1;
                sim_total += aux[i];
            }
        }
        if (sim_err || sim_total != total) {
            printf("FAIL trial=%d: 模拟 CheckHubcap 不一致 err=%d sim=%ld total=%ld\n",
                   trial, sim_err, sim_total, total);
            return 1;
        }
        if (total != 2 * best) {
            printf("FAIL trial=%d: total=%ld 暴力=%ld\n", trial, total, best);
            return 1;
        }
        long vsum = 0;
        for (int i = 0; i < H.ntri; i++) vsum += H.v[i];
        if (2 * vsum != total) {
            printf("FAIL trial=%d: 发射 Σv=%ld 但 total=%ld（重建不一致）\n", trial, vsum, total);
            printf("d=%d mtx:\n", d);
            for (int i = 0; i < d; i++) {
                for (int j = 0; j < d; j++) printf("%d ", mtx[i * d + j]);
                printf("\n");
            }
            printf("emitted ntri=%d:", H.ntri);
            for (int i = 0; i < H.ntri; i++)
                printf(" (%d,%d,%d)", H.x[i], H.y[i], H.v[i]);
            printf("\n");
            return 1;
        }
    }
    printf("OK: 20000 组随机对拍全通过（total=2·暴力最优、发射与记账一致、覆盖恰二）\n");
    return 0;
}
