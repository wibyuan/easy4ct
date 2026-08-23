/*
 * rsst_verify.h —— discharge.c 验证语义的 API 解耦库（对抗逻辑侧）
 *
 * 语义严格对应 Robertson–Sanders–Seymour–Thomas《Discharging Cartwheels》[D]
 * 与原版 discharge.c（1995/1997）。与 discharge.c 的关系：
 *   - 验证逻辑相同（轴/出口/条件/毂盖/骨架/断言树）
 *   - 无全局状态、无文件 IO 在库内、判定输出为“诊断线索”（给生成器使用的反馈）
 *   - 打印/命令行/运行统计全部外置到驱动层
 *
 * 本库不包含原版程序任何打印文案；所有判定以错误码 + 线索文本返回。
 * 现代 C（C17），无 K&R 旧式声明，无隐式声明。
 */
#ifndef RSST_VERIFY_H
#define RSST_VERIFY_H

#include <stdbool.h>
#include <stddef.h>

/* ── 常量（与 discharge.c 一致）─ */
#define RV_MAXVAL    12
#define RV_CARTVERT  (5 * RV_MAXVAL + 2)  /* 轴 l/u 的定义域 {0..60} */
#define RV_INFTY     12                   /* “12” = limited part 的上界 */
#define RV_MAXOUT    17                   /* 出厂口 pos/low/upp 数组容量（v0..v16） */
#define RV_MAXQUERY  27                   /* 提问最多顶点数（同 VERTS 减 1） */
#define RV_MAXOUTLETS 110                 /* 出口表容量（同 MAXOUTLETS） */
#define RV_MAXSYM     50                  /* 对称条目容量（同 MAXSYM） */
#define RV_MAXLEV     12                  /* 断言树最大层级 + 1（同 MAXLEV） */

/* ── 轴 axle：A = (l, u)，l,u: {1..5d} → {5..12}，l(0)=u(0)=d ── */
typedef struct {
    int low[RV_CARTVERT];
    int upp[RV_CARTVERT];
} rv_axle;

/* ── 出口 outlet：T = (M, r) ── */
typedef struct {
    int number;              /* ±规则号；恒非零 */
    int nolines;             /* |M(T)| */
    int value;               /* ±1（规范化后恒 r=1） */
    int pos[RV_MAXOUT];      /* 位置 p_i ∈ {1..5d} */
    int low[RV_MAXOUT];      /* 界 l_i（5..9） */
    int upp[RV_MAXOUT];      /* 界 u_i（5..8 | 12） */
} rv_outlet;

/* ── 定位出口 positioned outlet：(T, x) ── */
typedef struct {
    const rv_outlet *T;
    int x;                   /* 1..d */
} rv_posout;

/* ── 条件 condition：(n, m) ── */
typedef struct {
    int n;
    int m;
} rv_cond;

/* ── 构型矩阵（供提问构造与骨架测试使用；行 0 元数据）─ */
#define RV_MATVERTS 27
#define RV_MATDEG   13
typedef long rv_confmat[RV_MATVERTS][RV_MATDEG];

/* ── 提问 query / 提问树 question ── */
typedef struct {
    int u, v, z;   /* u,v,z 顺时针三角形；0/0 表示根查询（z0 可无） */
    int xi;        /* ξ(z)：全度数；环上顶点为 0 */
} rv_query;

typedef rv_query rv_question[RV_MAXQUERY];

/* ── 骨架邻接表（adjmat[u][v] = 与 u,v 成顺时针三角形的 w；无则 -1）─ */
typedef int rv_adjmat[RV_CARTVERT][RV_CARTVERT];

/* ── 边表 edgelist[deg(u)][deg(v)] 每对度数收集骨架边（起点/终点成对存放）─ */
#define RV_MAXELIST 134
typedef int rv_edgelist[RV_MAXVAL + 1][RV_MAXVAL + 1][RV_MAXELIST];

/* ── 诊断：判定失败处给出结构化线索（供生成器定向修正）─ */
typedef struct {
    int code;                /* 错误码（见下） */
    char detail[256];        /* 人类可读线索（英文短句，供日志/生成器解析） */
} rv_diag;

enum {
    RV_OK = 0,
    RV_ERR_AXLE_MISMATCH = 1,   /* 轴的某个位相界不含匹配（强制断言失败） */
    RV_ERR_T2 = 2,              /* 出口界 l<=u 违反 (T2) */
    RV_ERR_T3 = 3,              /* 出口界值域违反 (T3)；low>9 或 upp 非 {5..8,12} */
    RV_ERR_OUTLET_ILLEGAL_VERTEX = 4,
    RV_ERR_RULE_ILLEGAL_VERTEX = 5,
    RV_ERR_NONEDGE_IN_RULE = 6,
    RV_ERR_POSOUT_ILLEGAL = 7,
    RV_ERR_QUESTION_FAIL = 8,   /* 提问树遍历失败（骨架中无此题的正答路径） */
    RV_ERR_INDUCED = 9,         /* 像不是诱导子配置 */
    RV_ERR_RADIUS = 10,         /* 构型半径 > 2 */
    RV_ERR_CONF = 11,           /* 构型矩阵七条件失败 */
    RV_ERR_HUBCAP_COVER = 12,   /* 毂盖覆盖违反（每个轮辐恰两次） */
    RV_ERR_H2 = 13,             /* (H2) 上界违反 */
    RV_ERR_H1 = 14,             /* CheckBound 证明 L_d(A,x,y) <= v 失败 */
    RV_ERR_ILLEGAL_SYMMETRY = 15,
    RV_ERR_LEVEL = 16,          /* 断言树的层级/格式错误 */
    RV_ERR_NULL_CONDITION = 17, /* 空条件（0,0）被当作真条件使用 */
    RV_ERR_GENERIC = 18
};

/* ── 轴操作 ── */
void rv_axle_init(rv_axle *A, int deg);                 /* trivial 轴 Ω_d */
void rv_axle_copy(rv_axle *dst, const rv_axle *src);
bool rv_axle_is_trivial(const rv_axle *A);              /* 所有位 (5,12)？ */
void rv_axle_print(const rv_axle *A, char *buf, size_t n);

/* ── 条件 ── */
bool rv_cond_is_valid(const rv_cond *c, int deg);       /* n/m 值域检查 */
bool rv_cond_compatible(const rv_cond *c, const rv_axle *A, rv_diag *d);
rv_cond rv_cond_negate(const rv_cond *c);               /* ¬(n,m) = (n,1-m) */
bool rv_axle_refine(rv_axle *Aout, const rv_axle *Ain,
                    const rv_cond *c, rv_diag *d);      /* A ∧ c（含互补互补论断） */

/* ── 出口 ── */
void rv_outlet_init(rv_outlet *T);
bool rv_outlet_build(rv_outlet *T, int number, const rv_axle *skel,
                     const int X[17], const int Y[17], const int z[17],
                     const int b[17], rv_diag *d);
/* DoOutlet：规则→出口（X/Y 为 T(u,v) 模板方向，z/b 为输入序列）*/

int rv_outlet_forced(const rv_axle *A, const rv_outlet *T, int x);
/* (T,x) 被 A 强制 ⟹ 返回 T->value，否则 0 */
int rv_outlet_permitted(const rv_axle *A, const rv_outlet *T, int x);
/* (T,x) 被 A 允许 ⟹ 返回 T->value，否则 0 */
int rv_refl_forced(const rv_axle *A, const rv_outlet *T, int x);
/* τ^(x-1)σ M 强制测试（ReflForced 语义） */

/* ── 骨架（轴→邻接表/边表/辐扇展开）── */
void rv_get_adjmat(const rv_axle *A, rv_adjmat adjmat);
void rv_get_edgelist(const rv_axle *A, rv_edgelist el);

/* ── 提问（好配置出现测试：SubConf / RootedSubConf / CheckIso）── */
bool rv_question_ok(const rv_axle *A, const rv_question *Q,
                    int image[RV_CARTVERT], rv_diag *d);
bool rv_check_iso(const rv_confmat *L, const rv_axle *A,
                  const int image[RV_CARTVERT], rv_diag *d);
bool rv_conf_radius_le2(const rv_confmat *L, rv_diag *d);

/* ── 毂盖验证（CheckHubcap + CheckBound 语义）── */
bool rv_hubcap_ok(const rv_axle *A, const int *x, const int *y, const int *v,
                  int n, const rv_outlet *const tab[], int ntab,
                  const rv_question *const questions[], int nquestions,
                  rv_diag *d, int *out_total);

/* ── 断言树遍历（驱动层读取行，库负责语义）── */
typedef struct {
    const rv_axle *trivial;          /* Ω_d */
    rv_cond hist[RV_CARTVERT];       /* 条件历史链（H） */
    int hist_len;
    const rv_outlet *syms;           /* 对称表（T_0..T_{t-1}） */
    int nsyms;
} rv_context;

/* ── 构型矩阵装载（ReadConf 语义；文本行数组由驱动层提供）── */
int rv_conf_parse(rv_confmat *L, const char *const lines[], int nlines, int start,
                  char *name, size_t name_sz, int *next, rv_diag *d);
/* 返回: 1=读到一条（*next 指向下一段起点），0=EOF，-1=数据错误 */

/* ── 提问构造（GetQuestion 语义）── */
void rv_question_build(const rv_confmat *L, rv_question *Q);
bool rv_conf_radius_le2(const rv_confmat *L, rv_diag *d);

/* ── 骨架出现测试（SubConf + RootedSubConf 语义；image[0]=1 保向/0 反向）── */
bool rv_subconf(const rv_axle *A, const rv_question *Q, int image[RV_CARTVERT],
                rv_diag *d);

/* ── 轴可约性（Reduce 语义：骨架栈压低上界直至半可约全覆盖）── */
bool rv_axle_reducible(const rv_axle *A,
                       const rv_question *const questions[], int nquestions,
                       const rv_confmat *const confs[], rv_diag *d);

/* ── 毂盖验证（CheckHubcap + CheckBound 语义）── */
bool rv_hubcap_ok(const rv_axle *A, const int *x, const int *y, const int *v,
                  int n, const rv_outlet *const tab[], int ntab,
                  const rv_question *const questions[], int nquestions,
                  rv_diag *d, int *out_total);

/* ── 规则加载（ReadOutlets 语义：文本行 → 出口表）── */
int rv_outlets_load(const rv_axle *skel, const char *const lines[],
                    int nlines, rv_outlet *out, int maxn, rv_diag *d);

/* ── 断言树验证（(5.1) 语义；文本行数组 → 通过/失败 + 线索）── */
bool rv_verify_presentation(int deg, const char *const lines[], int nlines,
                            const rv_outlet *const tab[], int ntab,
                            const rv_question *const questions[], int nquestions,
                            rv_diag *d);

/* ── 实用：读取 conf 文件为行数组（驱动层 IO 帮助函数）── */
int rv_read_lines(const char *path, char **out, int maxn);
void rv_free_lines(char **lines, int n);

#endif /* RSST_VERIFY_H */
