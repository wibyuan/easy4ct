/*
 * gen.c —— 生成器（cert-generator）v0：构建-候选-对抗验收最小闭环
 *
 * 契约要点（与作者一致）：
 *   - 从 Ω_d 出发，用放电法逻辑构造断言树（条件细分+叶子处置），
 *     不引入原树数据/压缩/硬编码；
 *   - 候选 → 写成呈现文件（仓库内）→ 调对抗器 verify_rv（原版 discharge
 *     的逐字节库）→ 通过即 FOUND；失败读线索行号以驱动下一轮；
 *   - 预算耗尽如实报告 IMPOSSIBLE（当前策略）。
 *
 * v0 范围：闭环骨架。叶子处置首版仅"毂盖"（全覆盖自对 (i,i,v_i)），
 * 条件细分与对称/R 叶子留待后续（策略深化）。
 * 构建: gcc -std=c17 -O2 -Wall -Wextra -Werror gen.c -o gen
 */
#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define D_MIN 7
#define D_MAX 11
#define BC_PATH "../cert-verifier/verify_rv"   /* 对抗器（相对路径可在 Makefile 覆盖） */

/* ── 轴（生成侧维护；界 5..12，同 [D] §1）── */
typedef struct {
    int low[62];
    int upp[62];
} axle;

static void axle_init(axle *A, int d)
{
    A->low[0] = A->upp[0] = d;
    for (int i = 1; i <= 5 * d; i++) {
        A->low[i] = 5;
        A->upp[i] = 12;
    }
}

/* ── 呈现文件输出（[D] §5 行格式）── */
static void write_presentation(const char *path, int d, const int v[])
{
    FILE *f = fopen(path, "w");
    if (!f) { perror("write candidate"); exit(2); }
    fprintf(f, "Degree %d\n", d);
    fprintf(f, "L0 H ");
    for (int i = 1; i <= d; i++)
        fprintf(f, "(%d,%d,%d) ", i, i, v[i]);
    fprintf(f, "\n");
    fprintf(f, "Q.E.D.\n");
    fclose(f);
}

/* ── 对抗：fork+exec verify_rv，返回 0 通过，否则错误行号信息经 buf 传回 ── */
static int fight(const char *cand, char *out, size_t n)
{
    int pipes[2];
    if (pipe(pipes) != 0) return -1;
    pid_t pid = fork();
    if (pid == 0) {
        dup2(pipes[1], 2);
        close(pipes[0]);
        close(pipes[1]);
        execl(BC_PATH, BC_PATH, cand, (char *)0);
        _exit(127);
    }
    close(pipes[1]);
    ssize_t r = read(pipes[0], out, n - 1);
    close(pipes[0]);
    if (r < 0) r = 0;
    out[r] = '\0';
    int st;
    waitpid(pid, &st, 0);
    if (WIFEXITED(st) && WEXITSTATUS(st) == 0)
        return 0;
    return 1;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: gen <d|all> [outdir]\n");
        return 2;
    }
    const char *outdir = argc >= 3 ? argv[2] : "out";
    char cand[512], hint[512];

    int ds[5], nd = 0;
    if (strcmp(argv[1], "all") == 0)
        for (int d = D_MIN; d <= D_MAX; d++) ds[nd++] = d;
    else
        ds[nd++] = atoi(argv[1]);

    for (int k = 0; k < nd; k++) {
        int d = ds[k];
        axle A;
        axle_init(&A, d);
        /* v0 策略：全覆盖自对毂盖；v_i 取 (H2) 预算内均匀值（L_d 实际
         * 上界未知，先给预算上界，对抗结果指导后续细分/配对）*/
        int v[12];
        int total = 20 * (d - 6) + 1;         /* (H2) 允许的总预算 10(d-6)*2 */
        int base = total / (2 * d) + 1;
        for (int i = 1; i <= d; i++) v[i] = base;

        snprintf(cand, sizeof(cand), "%s/present-gen-%d", outdir, d);
        write_presentation(cand, d, v);
        int rc = fight(cand, hint, sizeof(hint));
        if (rc == 0) {
            printf("FOUND d=%d -> %s\n", d, cand);
            /* 原版黑盒终验 */
        } else {
            char line_hint[256] = "";
            char *p = strstr(hint, "line");
            if (p) snprintf(line_hint, sizeof(line_hint), "%s", p);
            printf("FAIL  d=%d (line-hint: %s)\n", d, line_hint);
        }
    }
    return 0;
}
