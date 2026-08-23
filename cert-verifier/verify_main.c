/*
 * verify_main.c —— 对抗库驱动（CLI）
 * 用法: verify <presentN> [--conf <unavoidable.conf>] [--rules <rules>]
 * 行为: 加载构型清单（编译提问）、规则（编译出口表）、呈现文件；调用
 *       rv_verify_presentation；输出通过/失败与诊断线索。
 * 之外提供 --verbose 打印统计（出口数/构型数）。
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rsst_verify.h"

#define MAXCONFS 640
#define MAXLINES 60000

static char *read_lines_buf[MAXLINES];
static rv_question questions[MAXCONFS];
static rv_confmat confs[MAXCONFS];
static rv_outlet outlet_buf[RV_MAXOUTLETS * 2];

int main(int argc, char *argv[])
{
    const char *present_path = NULL;
    const char *conf_path = "unavoidable.conf";
    const char *rules_path = "rules";
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--conf") == 0 && i + 1 < argc)
            conf_path = argv[++i];
        else if (strcmp(argv[i], "--rules") == 0 && i + 1 < argc)
            rules_path = argv[++i];
        else
            present_path = argv[i];
    }
    if (!present_path) {
        fprintf(stderr, "usage: verify <presentN> [--conf file] [--rules file]\n");
        return 2;
    }

    /* 呈现行 */
    int n = rv_read_lines(present_path, read_lines_buf, MAXLINES);
    if (n <= 0) {
        fprintf(stderr, "cannot read %s\n", present_path);
        return 3;
    }
    const char *pline[MAXLINES];
    for (int i = 0; i < n; i++)
        pline[i] = read_lines_buf[i];
    int deg = 0;
    if (sscanf(read_lines_buf[0], "Degree%d", &deg) != 1 || deg < 5 || deg > 12) {
        fprintf(stderr, "bad degree line in %s\n", present_path);
        return 3;
    }

    /* 构型清单 → 提问表 */
    int nconf = rv_read_lines(conf_path, read_lines_buf + n, MAXLINES - n);
    if (nconf < 0) {
        fprintf(stderr, "cannot read %s\n", conf_path);
        return 3;
    }
    int qstart = n;
    int nq = 0;
    {
        int idx = 0;
        char name[256];
        rv_diag d;
        const char *cline[MAXLINES];
        for (int i = 0; i < nconf; i++)
            cline[i] = read_lines_buf[qstart + i];
        while (1) {
            int next = 0;
            int rc = rv_conf_parse(&confs[nq], cline, nconf, idx,
                                   name, sizeof(name), &next, &d);
            if (rc == 0)
                break;
            if (rc < 0) {
                fprintf(stderr, "conf parse failed: %s\n", d.detail);
                return 4;
            }
            rv_question_build(&confs[nq], &questions[nq]);
            idx = next;
            nq++;
        }
    }
    fprintf(stderr, "configurations: %d\n", nq);

    /* 规则 → 出口表 */
    int nrvals = rv_read_lines(rules_path, read_lines_buf + qstart + nconf,
                               MAXLINES - qstart - nconf);
    if (nrvals < 0) {
        fprintf(stderr, "cannot read %s\n", rules_path);
        return 3;
    }
    const char *rline[MAXLINES];
    for (int i = 0; i < nrvals; i++)
        rline[i] = read_lines_buf[qstart + nconf + i];
    rv_axle basis;
    rv_axle_init(&basis, deg);
    rv_diag dr;
    int nout = rv_outlets_load(&basis, rline, nrvals,
                               outlet_buf, RV_MAXOUTLETS * 2, &dr);
    if (nout < 0) {
        fprintf(stderr, "outlets load failed: %s\n", dr.detail);
        return 5;
    }
    const rv_outlet *tab[RV_MAXOUTLETS * 2];
    for (int i = 0; i < nout && i < RV_MAXOUTLETS * 2; i++)
        tab[i] = &outlet_buf[i];
    fprintf(stderr, "outlets: %d (degree %d)\n", nout, deg);

    const rv_question *qarr[MAXCONFS];
    for (int i = 0; i < nq; i++)
        qarr[i] = &questions[i];

    rv_diag dv;
    char name[256]; (void)name;
    bool ok = rv_verify_presentation(deg, pline, n, tab, nout,
                                     qarr, nq, &dv);
    if (ok) {
        printf("%s: PRESENTATION OK\n", present_path);
        return 0;
    }
    printf("%s: FAILED (code %d): %s\n", present_path, dv.code, dv.detail);
    return 1;
}
