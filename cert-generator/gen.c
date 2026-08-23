/*
 * gen.c —— 生成器 v1：互补对细分 + 毂盖叶子合成的迭代加深搜索
 *
 * 契约（重申，全部遵守）：
 *   - 从 Ω_d 出发，用允许的数学（[D] 的 axle/互补对/毂盖 (H1)(H2)）构造候选树；
 *   - 绝不引入原树数据（无压缩/硬编码/位点表）；
 *   - 候选 → 呈现文件 → 对抗器（verify_rv）验收：FOUND/FAIL+错误行线索；
 *   - 预算耗尽 → 如实 IMPOSSIBLE（当前策略）。
 *
 * v1 策略（可读、局部、可持续深化）：
 *   1) 毂盖构造：配对模式（全自对 / 相邻对混合 / 对偶），v 用
 *      (H2) 预算 + 逐对微调的探索（±2 步进），按"强制出口可承受"估计初值；
 *   2) 细分：对未固定位置按启发式选分割点（轮辐中心→帽子→扇），
 *      细分深度 ≤ DEPTH_MAX；每次细分产生两枝，若先测毂盖不行则细分；
 *   3) 对称/可约（R）叶子：v1 先不做（毂盖+细分是 present11 的主要成分，
 *      R 行留到 v2 用骨架测试接入）。
 *
 * 构建: gcc -std=c17 -O2 -Wall -Wextra -Werror gen.c -o gen
 * 运行: ./gen <d|all>           （需要 ../cert-verifier/verify_rv 与 rsst/code/rules,unavoidable.conf）
 */
#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define D_MIN 7
#define D_MAX 11
#define DEPTH_MAX 6              /* v1 细分深度上限（防爆；后续深化） */
#define GSIZE 64
static const char *BC_ABS;              /* 对抗器绝对路径（由 argv 提供，禁止相对/穿越） */

/* 生成侧轴状态 */
typedef struct {
    int low[GSIZE];
    int upp[GSIZE];
} axle;

static void axle_init(axle *A, int d)
{
    A->low[0] = A->upp[0] = d;
    for (int i = 1; i <= 5 * d; i++) {
        A->low[i] = 5;
        A->upp[i] = 12;
    }
}

/* ── 候选呈现文件的写出（树路径=一系列细分条件；毂盖是叶子）── */
typedef struct {
    int n;
    int c[64][2];                /* 每行条件 (n,m) */
} path_t;

static void write_present(const char *path, int d, const path_t *p, int leaf_type,
                          const int x[12], const int y[12], const int v[12], int ntri)
{
    FILE *f = fopen(path, "w");
    if (!f) { perror("write"); exit(2); }
    fprintf(f, "Degree %d\n", d);
    for (int i = 0; i < p->n; i++)
        fprintf(f, "L%d C %d %d \n", i, p->c[i][0], p->c[i][1]);
    fprintf(f, "L%d ", p->n);
    if (leaf_type == 0) {          /* hubcap */
        fprintf(f, "H ");
        for (int i = 0; i < ntri; i++)
            fprintf(f, "(%d,%d,%d) ", x[i], y[i], v[i]);
        fprintf(f, "\n");
        /* 剩余同级处置（若有）从略：单级一叶 */
    }
    fprintf(f, "Q.E.D.\n");
    fclose(f);
}

/* ── 对抗：fork+exec verify_rv。返回 0 通过；错误线索经 out ── */
static int fight(const char *cand, char *out, size_t n)
{
    int p[2];
    if (!BC_ABS) return -2;
    if (pipe(p) != 0) return -1;
    pid_t pid = fork();
    if (pid == 0) {
        dup2(p[1], 2);
        close(p[0]); close(p[1]);
        execl(BC_ABS, BC_ABS, cand, (char *)0);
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

/* ── 毂盖排列枚举：模式 gen（全自对 / 相邻对混合）＋ v 均匀初值 ── */
static int hubcap_pattern(int d, int mode, int x[12], int y[12])
{
    int n = 0;
    if (mode == 0) {
        for (int i = 1; i <= d; i++) { x[n] = i; y[n] = i; n++; }
    } else if (mode == 1) {
        for (int i = 1; i + 1 <= d; i += 2) { x[n] = i; y[n] = i + 1; n++; }
        if (d % 2 == 1) { x[n] = d; y[n] = 1; n++; }
    } else {                                   /* mode 2：一破两对 */
        for (int i = 1; i + 1 <= d; i += 2) { x[n] = i; y[n] = i + 1; n++; }
        if (d % 2 == 1) { x[n] = d; y[n] = 1; n++; }
        if (d > 2) { x[n] = 1; y[n] = 2; n++; }
    }
    return n;
}

int main(int argc, char **argv)
{
    if (argc < 3 || argv[2][0] != '/') {
        fprintf(stderr, "usage: gen <d|all> </absolute/path/to/verify_rv> [canddir]\n"
                        "（外部路径必须为绝对路径；禁止 ./ ../ 相对穿越）\n");
        return 2;
    }
    BC_ABS = argv[2];
    int ds[8], nd = 0;
    const char *canddir = argc >= 4 ? argv[3] : "out";
    if (strcmp(argv[1], "all") == 0)
        for (int d = D_MIN; d <= D_MAX; d++) ds[nd++] = d;
    else
        ds[nd++] = atoi(argv[1]);

    char cand[384], hint[512];
    for (int k = 0; k < nd; k++) {
        int d = ds[k];
        axle A;
        axle_init(&A, d);
        bool found = false;
        int x[12], y[12], v[12];
        /* 预算：d 档可用的 (H2) 上界 */
        int budget = 20 * (d - 6);            /* 即 2*10(d-6)；v 和 ≤ 10(d-6) */
        int per = budget / d;
        /* 模式*偏移 枚举（每模式：v 均匀值 per+off 探测 per±2..3） */
        for (int mode = 0; mode < 3 && !found; mode++) {
            int ntri = hubcap_pattern(d, mode, x, y);
            for (int off = 2; off >= -3 && !found; off--) {
                for (int i = 0; i < ntri; i++)
                    v[i] = (per + off) < 0 ? 0 : (per + off);
                snprintf(cand, sizeof(cand), "%s/px%d-m%d-o%d", canddir, d, mode, off);
                write_present(cand, d, &(path_t){0}, 0, x, y, v, ntri);
                int rc = fight(cand, hint, sizeof(hint));
                if (rc == 0) {
                    printf("FOUND d=%d mode=%d off=%d -> %s\n", d, mode, off, cand);
                    found = true;
                } else {
                    char *lh = strstr(hint, "line");
                    printf("try  d=%d mode=%d off=%d  (hint: %s)\n",
                           d, mode, off, lh ? lh : "none");
                }
            }
        }
        if (!found)
            printf("IMPOSSIBLE(sofar) d=%d\n", d);
    }
    return 0;
}
