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
#define MAXOUTLETS 110
#define MAXSYM_ACTIVE 50    /* rv MAXSYM：活跃对称记录上限，超出即对抗器 Error */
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

/* （构型装载与提问构造已删除：可约性判定改由对抗库权威查询
 * verify_rv --reducible 提供，生成器不再复刻 conf/questions 数学。） */

/* （make_question 已删除——提问构造随可约性查询一并移交对抗库。） */

/* （骨架三角形表、边表、SubConf/RootedSubConf/find_good/reducible_walk
 * 全部删除——可约性判定由对抗库权威查询 verify_rv --reducible 提供。
 * 生成器保留的本地数学只剩：axle/条件细分算术、(H2) 预算算术、
 * S 强制的逐位比较（线索级），终判一律在对抗器。 */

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
    pline *ln;
    int cnt;
    int cap;
} pseq;

/* 层级哨兵的帧栈转储（定义在 frame/stk2 之后） */
static void dbg_dump_frames(void);

static void seq_reserve(pseq *s, int need)
{
    if (need <= s->cap) return;
    int c = s->cap ? s->cap : 4096;
    while (c < need) c *= 2;
    s->ln = realloc(s->ln, (size_t)c * sizeof(pline));
    if (!s->ln) { fprintf(stderr, "oom: seq grow\n"); exit(30); }
    s->cap = c;
}

static void seq_add(pseq *s, pline l)
{
    /* 层级一致性哨兵：呈现文件中相邻行的层差必须恰为 ±1（[D] §5 (iv)）。
     * 违规即生成器状态机已腐化——当场转储帧栈与序列尾部并中止。 */
    if (s->cnt > 0) {
        int prev = s->ln[s->cnt - 1].lvl;
        if (l.lvl < 0 || (l.lvl > prev + 1) || (l.lvl < prev - 1)) {
            fprintf(stderr, "SEQ-BREAK: new L%d after L%d (cnt=%d)\n",
                    l.lvl, prev, s->cnt);
            fprintf(stderr, "  tail:");
            for (int i = (s->cnt > 6 ? s->cnt - 6 : 0); i < s->cnt; i++)
                fprintf(stderr, " [i%d L%d k%d]", i, s->ln[i].lvl, s->ln[i].kind);
            fprintf(stderr, "\n");
            dbg_dump_frames();
            exit(77);
        }
    }
    seq_reserve(s, s->cnt + 1);
    s->ln[s->cnt++] = l;
}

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

/* ── 扩展条件枚举（GEN_EXT=1 门控，默认关闭、旧路径逐字不动）：
 * 全位置（轮辐/帽/扇）× 正负 m。负 m (n,-s) 把分支劈成"子轴 ≤s / 继续链 ≥s+1"，
 * 是 RSST 深层呈现的主要剪枝语句；扇位需 rv CheckCondition 的 (C3) 兼容：
 * n=jd+i 时要求所属轮辐 l_A(i)=u_A(i)≥j+4。
 * 可行性逐条对照 rv CheckCondition 的检查序（顶点/条件值域/C3/界），不得放宽。 ── */
static bool cond_feasible(const axle *A, int n, int m)
{
    int deg = A->low[0];
    if (n < 1 || n > 5 * deg) return false;
    if (m < -8 || m > 9 || (m > -5 && m < 6)) return false;
    int j = (n - 1) / deg, i = (n - 1) % deg + 1;
    if (n > 2 * deg && (A->low[i] != A->upp[i] || A->low[i] < j + 4))
        return false;
    if (m > 0) {
        if (!(A->low[n] < m && m <= A->upp[n])) return false;
    } else {
        if (!(A->low[n] <= -m && -m < A->upp[n])) return false;
    }
    return true;
}

/* 同一全序下严格取"上一个候选之后"的第一个可行者。
 * 全序：(n 升序, 秩升序)；秩表 = {+6,+7,+8,+9,-5,-6,-7,-8}（正 m 优先）。
 *
 * 随机扰动（GEN_SEED 设定后激活）：在全体可行候选中均匀抽取，替代固定全序。
 * 动机：确定性字典序下降的闭合时间是任意 tie-break 下的混沌运气——同一算法
 * 因无关顺序差即可差一个数量级（S 行号修复前后 d=11 的对照实证）。均匀随机
 * 破坏脆弱性而不引入任何实例数据；配合外层换种子重启，把"一次轨迹的运气"
 * 换成"分布上的成功率"。终止性不受影响：每次施加 ¬c 单调收紧一个界，
 * 同一 (n,m) 在同链上不可复选（收紧后立即失可行）。 */
static const int RANK[8] = {6, 7, 8, 9, -5, -6, -7, -8};
static const int RANK_NF[8] = {-5, -6, -7, -8, 6, 7, 8, 9};
/* GEN_NEGBASE：负基座+正逃逸（RSST d9 链符号模式实测 ----+/-----+/----++：
 * −5 横向铺开后，单顶点 +7/+8/+9 正逃逸即被毂盖吃掉；深负 −6..−8 殿后） */
static const int RANK_NB[8] = {-5, 6, 7, 8, 9, -6, -7, -8};
/* GEN_NEGESC：负基座+强正逃逸（E6 教训：整块正轮插在 −6 前会饿死全小 R 路
 * 径；且 RSST 逃逸集中于 +7/+8/+9——d9 实测其 +8/+9=209 个而我方 6/0）。
 * 秩序 = −5 基座 → 强逃逸 → 深负精化 → 弱 +6 垫底 */
static const int RANK_NE[8] = {-5, 7, 8, 9, -6, -7, -8, 6};
static int neghub_on = -1;   /* GEN_NEGHUB 门控：帽/扇位（n>d）负条件优先秩序 */
static int majorm_on = -1;   /* GEN_MAJORM 门控：秩为主序（先横后纵，消同顶点连升） */
static int negfirst_on = -1; /* GEN_NEGFIRST 门控：MAJORM 下负轮前置 */
static int negbase_on = -1;  /* GEN_NEGBASE 门控：负基座+正逃逸秩序 */
static int negesc_on = -1;   /* GEN_NEGESC 门控：负基座+强正逃逸秩序 */
static int sbase_on = -1;    /* GEN_SBASE 门控：轮内顶点序 轮辐→帽→扇 */
static int ndesc_on = -1;    /* GEN_NDESC 门控：轮内顶点降序 */
static int compound_on = -1; /* GEN_COMPOUND 门控：复合轮次表（RSST d9 语法） */
static unsigned long long g_rng = 0;
static int rnd_on = -1;

static unsigned long long rnd(void)
{
    g_rng ^= g_rng << 13;
    g_rng ^= g_rng >> 7;
    g_rng ^= g_rng << 17;
    return g_rng;
}

static bool pick_next_ext(const axle *A, int last_n, int last_m, int skip,
                          int *pn, int *pm)
{
    static const char *seedenv = NULL;
    if (rnd_on < 0) {
        seedenv = getenv("GEN_SEED");
        rnd_on = (seedenv != NULL && seedenv[0] != '\0');
        if (rnd_on) {
            g_rng = 0x9E3779B97F4A7C15ULL ^ (unsigned long long)atoll(seedenv);
            if (!g_rng) g_rng = 1;
        }
    }
    int d = A->low[0];
    if (rnd_on) {
        static int cn[5 * 64], cm[8 * 64];
        int K = 0;
        for (int n = 1; n <= 5 * d; n++)
            for (int r = 0; r < 8; r++)
                if (cond_feasible(A, n, RANK[r]) && K < 5 * 64) {
                    cn[K] = n; cm[K] = RANK[r]; K++;
                }
        if (!K) return false;
        int i = (int)(rnd() % (unsigned)K);
        *pn = cn[i]; *pm = cm[i];
        return true;
    }
    /* GEN_MAJORM（秩为主序）：先整轮 +6 扫全部顶点，再 +7 轮……负条件殿后。
     * 对照 RSST 链骨架（present10 根链 C10..C5 各一击 +6 横向铺开，L3 即分叉
     * 爆发）：n 为主序会让子帧游标在同顶点上连升（实测我方根链 C1+6,+7,+8,+9
     * 烧四层才开始横向），树深爆涨、分支迟发。游标"严格其后"按 (秩,顶点)
     * 全序解析；终止性论证不变（每步 ¬c 单调收紧、全序严格前进）。 */
    if (majorm_on < 0) majorm_on = getenv("GEN_MAJORM") != NULL;
    if (majorm_on) {
        /* GEN_NEGFIRST：负轮前置。证据（cmp-present，RSST 自家语法随度数换挡）：
         * d=11/10 负条件占 27-29%，d=9 骤升至 79%（R 尾负 300/301，H 链内
         * 4294/5737）——低档位靠负分裂把小度数情形尽早关掉。我方 majorm9
         * 负条件 35/20203≈0，叶子数翻倍（3138 vs 1404）。 */
        /* GEN_COMPOUND：复合轮次表。RSST d9 根对拍语法：轮辐 −5 基座 →
         * 强正逃逸(+7/+8/+9) → 帽/扇 −5 → 深负精化(−6/−7/−8) → 弱 +6。
         * 此前变体都无法表达"同一 m 分属不同位置类轮次"：
         *   E7 NEGESC=逃逸在全体 −5 之后；E8 SBASE=只调轮内顶点序。 */
        if (compound_on < 0) compound_on = getenv("GEN_COMPOUND") != NULL;
        if (compound_on) {
            static const int CM[9] = {-5, 7, 8, 9, -5, -6, -7, -8, 6};
            static const int CC[9] = { 1, 7, 7, 7,  6,  7,  7,  7, 7};
            int lo0[9], hi0[9];
            for (int q = 0; q < 9; q++) {
                if (CC[q] == 1)      { lo0[q] = 1;         hi0[q] = d; }
                else if (CC[q] == 2) { lo0[q] = d + 1;     hi0[q] = 2 * d; }
                else if (CC[q] == 3) { lo0[q] = 2 * d + 1; hi0[q] = 5 * d; }
                else if (CC[q] == 6) { lo0[q] = d + 1;     hi0[q] = 5 * d; }
                else                 { lo0[q] = 1;         hi0[q] = 5 * d; }
            }
            int cr = 0;
            if (last_n > 0 && last_m != 0) {
                int found = 0;
                for (int q = 8; q >= 0 && !found; q--)
                    if (CM[q] == last_m && last_n >= lo0[q] && last_n <= hi0[q]) {
                        cr = q; found = 1;
                    }
                if (!found) return false;            /* 上次不在轮次表：异常 */
            }
            for (int q = cr; q < 9; q++) {
                int st = lo0[q];
                if (q == cr && last_n > 0 && last_m != 0)
                    st = (last_n >= lo0[q] && last_n <= hi0[q]) ? last_n + 1
                                                                : hi0[q] + 1;
                for (int n = st; n <= hi0[q]; n++)
                    if (cond_feasible(A, n, CM[q])) {
                        if (skip > 0) { skip--; continue; }
                        *pn = n; *pm = CM[q]; return true;
                    }
            }
            return false;
        }
        if (negfirst_on < 0) negfirst_on = getenv("GEN_NEGFIRST") != NULL;
        if (negbase_on < 0) negbase_on = getenv("GEN_NEGBASE") != NULL;
        if (negesc_on < 0) negesc_on = getenv("GEN_NEGESC") != NULL;
        if (sbase_on < 0) sbase_on = getenv("GEN_SBASE") != NULL;
        const int *RK = RANK;
        if (negesc_on) RK = RANK_NE;
        else if (negbase_on) RK = RANK_NB;
        else if (negfirst_on) RK = RANK_NF;
        /* GEN_SBASE：轮内顶点序改为 轮辐→帽→扇（各自升序）。证据：RSST d9
         * 叶链前5位全轮辐占 52%（我方 34%）、第5位仍在轮辐 58% vs 39%——
         * 负基座是纯轮辐横铺，帽/扇负条件殿后出现。 */
        int P[64], np = 0;
        if (sbase_on && 5 * d < 64) {
            for (int i = 1; i <= d; i++) P[np++] = i;
            for (int i = d + 1; i <= 2 * d; i++) P[np++] = i;
            for (int i = 2 * d + 1; i <= 5 * d; i++) P[np++] = i;
        }
        /* GEN_NDESC：轮内顶点降序。证据：RSST 两档根基座都从高位轮辐降序锚定
         * （d9: S9,S8,S7,S6,S5；d10: S10..S5），我方升序；规则/构型沿环的取向
         * 未必 σ 对称，方向可能是可见的最后结构差。 */
        if (ndesc_on && !np && 5 * d < 64) {
            for (int i = 5 * d; i >= 1; i--) P[np++] = i;
        }
        int sr = 0, n0 = 1;
        if (last_n > 0 && last_m != 0) {
            while (sr < 8 && RK[sr] != last_m) sr++;
            if (sr == 8) return false;                   /* 上次 m 不在秩表：异常 */
            n0 = last_n + 1;                             /* 同秩内严格其后 */
        }
        for (int r = sr; r < 8; r++) {
            if (np) {
                int t0 = 0;
                if (r == sr && last_n > 0 && last_m != 0)
                    for (int q = 0; q < np; q++)
                        if (P[q] == last_n) { t0 = q + 1; break; }
                for (int t = t0; t < np; t++)
                    if (cond_feasible(A, P[t], RK[r])) {
                        if (skip > 0) { skip--; continue; }
                        *pn = P[t]; *pm = RK[r]; return true;
                    }
            } else {
                for (int n = (r == sr ? n0 : 1); n <= 5 * d; n++)
                    if (cond_feasible(A, n, RK[r])) {
                    if (skip > 0) { skip--; continue; }
                    *pn = n; *pm = RK[r]; return true;
                }
            }
        }
        return false;
    }
    for (int n = 1; n <= 5 * d; n++) {
        int r0 = 0;
        if (last_n > 0 && n < last_n) continue;         /* 全序中已整体越过 */
        /* GEN_NEGHUB（帽/扇位负优先秩序）：RSST 的 R 链尾击几乎全部落在
         * 帽/扇位的负条件（present10 实测 99/103 链尾为负，其中帽扇 76），
         * 而正 m 秩表把负条件压到每位最后，字典序贪心永远轮不到——这是
         * R 叶饥饿与呈现赘余的归因。门控默认关闭、旧路径逐字不动。 */
        const int *ORD = RANK;
        int NO = 8;
        int ordv[8], nord = 0;
        if (neghub_on < 0) neghub_on = getenv("GEN_NEGHUB") != NULL;
        if (neghub_on && n > d) {
            for (int r = 0; r < 8; r++) if (RANK[r] < 0) ordv[nord++] = RANK[r];
            for (int r = 0; r < 8; r++) if (RANK[r] > 0) ordv[nord++] = RANK[r];
            ORD = ordv;
            NO = nord;
        }
        if (n == last_n) {
            while (r0 < NO && ORD[r0] != last_m) r0++;
            if (r0 == NO) return false;                  /* 上次 m 不在秩表：异常 */
            r0++;                                        /* 严格其后 */
        }
        for (int r = r0; r < NO; r++) {
            if (cond_feasible(A, n, ORD[r])) {
                if (skip > 0) { skip--; continue; }
                *pn = n; *pm = ORD[r]; return true;
            }
        }
    }
    return false;
}

static int ext_mode = -1;   /* GEN_EXT 门控 */
static bool pick_next_auto(const axle *A, int last_n, int last_m, int *pn, int *pm)
{
    if (ext_mode < 0) ext_mode = getenv("GEN_EXT") != NULL;
    if (ext_mode) return pick_next_ext(A, last_n, last_m, 0, pn, pm);
    return pick_next(A, last_n, last_m, pn, pm);
}


/* ── 对抗库出口编码的本地视图（仅供 S 强制的逐位比较作线索；
 * 出口表的权威构建在对抗库内部，生成器不再复刻 ReadOutlets/DoOutlet。）── */
typedef struct { int number, nolines, value, pos[17], low[17], upp[17]; } outlet;
typedef struct { const outlet *T; int x; } posout;

/* 128 位轴签名键（叶裁决缓存与查询缓存共用） */
typedef struct { uint64_t h1, h2; } mkey;

typedef struct { int x[12], y[12], v[12], ntri; } hubcap;

/* （load_outlets/DoOutlet_local 已删除——出口表的权威构建在对抗库内部，
 * 生成器仅在 --query/--reducible 的输出中消费其判定结果。 */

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

/* （毂盖 v 不再来自形态族：由对抗库 L_d 查询 API 精确给出
 * （verify_rv --query，单一权威实现），族表枚举与本地 CheckBound
 * 复刻均已移除。） */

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
    if (WIFEXITED(st) && WEXITSTATUS(st) == 42)
        fprintf(stderr, "CHILD42 %s cand-lines~%s\n", exe, cand);
    return (WIFEXITED(st) && WEXITSTATUS(st) == 0) ? 0 : 1;
}

/* 过程裁决：仅对抗库（与原版逐字节语义等价，make check 回归保证）。
 * 原版 discharge 不逐 probe 陪跑——其角色是终局验收权威（build_loop
 * 返回 FOUND 前，由 main 对最终产物单独跑一次原版），省一半进程开销。 */
static int fight(const char *cand, char *out, size_t n)
{
    return fight_one(BC_ABS, cand, out, n);
}

/* 终局验收：FOUND 判据的第 2 条——原版 rsst discharge 必须独立通过。
 * 返回 0 = 原版 verified；非 0 = 失败（此时 FOUND 不成立，如实报错退出：
 * 若发生即说明 verify_rv 与原版存在语义分歧，属对抗库事故而非搜索失败）。 */
static int final_acceptance(const char *cand)
{
    char out[256];
    return fight_one(ORIG_ABS, cand, out, sizeof(out));
}

/* ── 权威查询：写轴文件 → 调对抗库查询入口 → 解析结果。
 * 单一权威实现，生成器不做本地重判。 ──
 * 草稿文件按 PID 后缀隔离：并发运行（后台长跑 + 前台实验）共用 canddir 时，
 * 共享草稿名会被互相撕写——对抗器读到半截轴文件即 exit(53)，双方全灭。 */
static char SCR[32];   /* ".<pid>" 形态的后缀 */

static const char *scr(const char *base)
{
    static char buf[128];
    snprintf(buf, sizeof(buf), "%s%s", base, SCR);
    return buf;
}

static int write_axle_file(const axle *A, const char *path)
{
    FILE *F = fopen(path, "w");
    if (!F) return -1;
    fprintf(F, "D %d\n", A->low[0]);
    for (int i = 1; i <= 5 * A->low[0]; i++)
        fprintf(F, "P %d %d %d\n", i, A->low[i], A->upp[i]);
    fclose(F);
    return 0;
}

/* 查可约性（Reduce 权威判定）：返回 1/0/-1（查询失败） */
static int query_reducible(const axle *A, const char *tmpfile)
{
    if (write_axle_file(A, tmpfile) < 0) return -1;
    char cmd[1024], buf[256];
    snprintf(cmd, sizeof(cmd), "%s --reducible %s", BC_ABS, tmpfile);
    FILE *Q = popen(cmd, "r");
    if (!Q) return -1;
    int val = -1;
    while (fgets(buf, sizeof(buf), Q))
        if (sscanf(buf, "RV_RED %d", &val) == 1) break;
    pclose(Q);
    return val;
}

/* 查 L_d(A,x,y) 全矩阵批量版：一次进程答全部 (i,j) 对。
 * mtx 按 1..d 行主序填入；返回 0 成功，-1 失败。 */
static int query_ld_matrix(const axle *A, int d, int *mtx, const char *tmpfile)
{
    if (write_axle_file(A, tmpfile) < 0) return -1;
    char pairfile[640], cmd[1400], buf[256];
    snprintf(pairfile, sizeof(pairfile), "%s.pairs", tmpfile);
    FILE *P = fopen(pairfile, "w");
    if (!P) return -1;
    for (int i = 1; i <= d; i++)
        for (int j = 1; j <= d; j++)
            fprintf(P, "%d %d\n", i, j);
    fclose(P);
    /* GEN_LDSAFE：安全批量（--ldsbatch）——回退不可判定的对返回 -1，
     * 查询进程存活；build_hubcap 对负值对保守跳过。d≥9 无死亡查询，行为不变。 */
    static int ldsafe_on = -1;
    if (ldsafe_on < 0) ldsafe_on = getenv("GEN_LDSAFE") != NULL;
    snprintf(cmd, sizeof(cmd), "%s %s %s %s", BC_ABS,
             ldsafe_on ? "--ldsbatch" : "--ldbatch", tmpfile, pairfile);
    FILE *Q = popen(cmd, "r");
    if (!Q) return -1;
    int got = 0, need = d * d;
    while (got < need && fgets(buf, sizeof(buf), Q)) {
        int v;
        if (sscanf(buf, "RV_LD %d", &v) == 1)
            mtx[got++] = v;
    }
    pclose(Q);
    return got == need ? 0 : -1;
}

/* ── 查询结果缓存（轴签名 → 可约判定 / L_d 矩阵）。
 * DFS 回溯会反复重访同一节点；对抗库查询是轴状态的确定函数，
 * 缓存只消除重复子进程开销，不改变任何裁决。 ── */
#define QC_RED_UNKNOWN (-1)
#define QC_RED_UNSAFE  (-2)   /* 查询死亡（rv Reduce 爆栈 exit42），按不可约处置 */
typedef struct {
    uint64_t h1, h2;
    int red;          /* QC_RED_UNKNOWN / 0 / 1 */
    int *mtx;         /* d*d 的 L_d 矩阵（堆上，懒查询），NULL=未查 */
} qcent;
static qcent *qctab;
static size_t qccap, qccount;

static qcent *qc_slot(const mkey k)
{
    if (!qctab) return NULL;
    size_t j = (size_t)(k.h1 >> 32) & (qccap - 1);
    while (qctab[j].h1 || qctab[j].h2) {
        if (qctab[j].h1 == k.h1 && qctab[j].h2 == k.h2) return &qctab[j];
        j = (j + 1) & (qccap - 1);
    }
    return NULL;
}

static qcent *qc_insert(const mkey k, int d)
{
    if (k.h1 == 0 && k.h2 == 0) return NULL;
    if (qccap == 0 || qccount * 10 >= qccap * 7) {
        size_t ncap = qccap ? qccap * 2 : (1u << 20);
        qcent *nt = calloc(ncap, sizeof(qcent));
        if (!nt) { fprintf(stderr, "qc alloc fail\n"); exit(30); }
        for (size_t i = 0; i < qccap; i++) {
            if (!qctab[i].h1 && !qctab[i].h2) continue;
            size_t j = (size_t)(qctab[i].h1 >> 32) & (ncap - 1);
            while (nt[j].h1 || nt[j].h2) j = (j + 1) & (ncap - 1);
            nt[j] = qctab[i];
        }
        free(qctab);
        qctab = nt; qccap = ncap;
    }
    size_t j = (size_t)(k.h1 >> 32) & (qccap - 1);
    while (qctab[j].h1 || qctab[j].h2) j = (j + 1) & (qccap - 1);
    qctab[j].h1 = k.h1; qctab[j].h2 = k.h2;
    qctab[j].red = QC_RED_UNKNOWN;
    qctab[j].mtx = calloc((size_t)d * d, sizeof(int));
    if (!qctab[j].mtx) { fprintf(stderr, "qc mtx alloc fail\n"); exit(30); }
    memset(qctab[j].mtx, -1, (size_t)d * d * sizeof(int)); /* -1=未查 */
    qccount++;
    return &qctab[j];
}


/* ── 毂盖构造：配对+环的精确最小代价覆盖（位掩码 DP）。
 * rv CheckHubcap 的结构约束：三元组集合须为"不相交匹配 + 其余成环"——
 * 每个轮辐要么恰出现在一个配对 (x,y,v) 中（x、y 各计一次出现），要么
 * 单独成环 (x,x,v)（一次列出计两次出现）；rv 记账每条贡献 2v，
 * (H2) 即 total=2·Σcost ≤ 20(d-6)+1。取 cost(环 i)=L_d(i,i)、
 * cost(配对 i,j)=L_d(i,j)，DP 求最小 Σcost 覆盖。返回 0 成功。 ── */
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
        /* GEN_LDSAFE：负值对=未知（--ldsbatch 回退放弃），保守跳过——
         * 只用权威值构覆盖，可行性可能低估但绝不高估 */
        if (mtx[s * d + s] >= 0) {
            long c1 = dp[m] + mtx[s * d + s];          /* 环 */
            if (dp[m1] < 0 || c1 < dp[m1]) { dp[m1] = c1; cs[m1] = 0; cj[m1] = (signed char)s; }
        }
        for (int t = s + 1; t < d; t++) {           /* 配对 */
            if (m & (1u << t)) continue;
            if (mtx[s * d + t] < 0) continue;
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
    axle pre_axle;             /* 本层最后一个 C 行写入前的轴快照：
                                * 撤销 C 行时必须一并回退 cur——文件里删了
                                * 该 C，验证器重放就不会有它的 ¬c 效果，
                                * 内部轴若保留即与文件永久分叉（腐化根因） */
    int pre_cn[DEPTH_MAX + 2], pre_cm[DEPTH_MAX + 2];   /* 最后一个 C 写入前的 cond 快照 */
    int cn0[DEPTH_MAX + 2], cm0[DEPTH_MAX + 2];         /* 本层入栈时刻的 cond 快照：
                                * rv 的 cond 只由文件前缀决定；剪行后不同步回退，
                                * 幽灵残值会进入对称源 T（S 拒绝根因，2026-08-25） */
} frame;

static frame stk2[DEPTH_MAX + 4];
static int g_top;   /* 哨兵转储用：build_loop 每轮同步 */

static void dbg_dump_frames(void)
{
    fprintf(stderr, "  frames top=%d:", g_top);
    for (int t = 0; t <= g_top && t < DEPTH_MAX + 4; t++)
        fprintf(stderr, " [d%d cm%d pc%d sf%d ln%d lt%d]",
                stk2[t].depth, stk2[t].cnt_mark, stk2[t].pre_c_cnt,
                stk2[t].sub_failed, stk2[t].last_n, stk2[t].last_t);
    fprintf(stderr, "\n");
}

/* 转换追踪（GEN_TRACE 开启时）：每次 top/--、恢复、追加都记一行，
 * 用于定位帧栈与序列长度的第一处失配。 */
static int trace_on = -1;
static void tr(const char *what, int top, int cnt, int a, int b)
{
    if (trace_on < 0) trace_on = getenv("GEN_TRACE") != NULL;
    if (trace_on)
        fprintf(stderr, "[TR] %s top=%d cnt=%d %d=%d\n", what, top, cnt, a, b);
}
static int g_top;
static const char *canddir = "out";
static long g_probes, g_accepts;       /* 进度观测 */
static int g_maxlen;
static long g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red;   /* 拒因分类 */

/* ── L0 记忆化：叶裁决缓存（轴状态+候选 → 拒绝）。
 * 对抗器裁决是状态的确定函数（H: f(A,v)；S: g(A,T,k,ε)），DFS 回溯中
 * 相同状态重复出现时直接跳过已拒候选。128 位双哈希键防误跳。
 * 只缓存拒绝（接受即全局 FOUND 终止，无需缓存）。 ── */
#include <stdint.h>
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
 *   depth12 — 细分深度上限放宽到 12（默认 9）
 * 未列出的项保持默认全开。用于控制变量验证各模块贡献。 ── */
static int ab_no_sym, ab_no_rpred, ab_no_h;
static int ab_depth_max = -1;          /* -1 = DEPTH_MAX */
static void ablation_init(void)
{
    const char *e = getenv("GEN_ABL");
    if (!e) return;
    if (strstr(e, "nosym")) ab_no_sym = 1;
    if (strstr(e, "norpred")) ab_no_rpred = 1;
    if (strstr(e, "noh")) ab_no_h = 1;
    if (strstr(e, "depth12")) ab_depth_max = 12;
    fprintf(stderr, "[abl] nosym=%d norpred=%d noh=%d depth<%d\n",
            ab_no_sym, ab_no_rpred, ab_no_h,
            ab_depth_max < 0 ? DEPTH_MAX : ab_depth_max);
}

/* 追加一行 → 补占位 Q.E.D. → fight。返回：1=该行被接受（错误落在占位行），
 * 0=该行被拒（撤销由调用者 s->cnt-- 完成），2=完整通过（FOUND）。 */
static int probe_line(int d, pseq *s, const pline *l, const axle *A,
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
        if (getenv("GEN_DBG")) {
            fprintf(stderr, "HJ line=%d v=[", s->cnt + 2 - 1);
            for (int q = 0; q < l->ntri; q++)
                fprintf(stderr, "%d%s", l->v[q], q + 1 < l->ntri ? "," : "");
            fprintf(stderr, "] hint=%.60s\n", hint);
            /* H1 现场留档：候选 present + 生成器视角轴，供离线对拍
             * （--ldbatch 重放 v 值、RV_DBG 对拍验证时轴状态） */
            if (strstr(hint, "upper bound") && g_rej_h1 <= 20) {
                char pf[640], af[640];
                snprintf(pf, sizeof(pf), "%s/hfail-%ld.present", canddir, g_rej_h1);
                snprintf(af, sizeof(af), "%s/hfail-%ld.axle", canddir, g_rej_h1);
                FILE *C = fopen(cand, "r"), *O = fopen(pf, "w");
                if (C && O) { int ch; while ((ch = fgetc(C)) != EOF) fputc(ch, O); }
                if (C) fclose(C);
                if (O) fclose(O);
                write_axle_file(A, af);
            }
        }
    } else if (l->kind == K_S) {
        g_rej_sym++;
        if (getenv("GEN_DBG") && g_rej_sym <= 15) {
            fprintf(stderr, "SJ line=%d k=%d e=%d srclvl=%d hint=%.70s\n",
                    s->cnt + 2 - 1, l->sk, l->se, l->sl, hint);
            /* SJT 取证：被拒 S 行引用源的生成器侧 T 全文 + 本地判定复算
             * + cond 残留与 sym 栈清单——与验证器 RVSYM-T/A 逐位对拍，
             * 定位"本地放行、对抗器拒绝"的分歧面（默认路径零变化） */
            for (int q = 0; q < nsyms; q++) {
                if (syms[q].src_line != l->sm) continue;
                sym_entry *SE = &syms[q];
                fprintf(stderr, "SJT src=%d lvl=%d nolines=%d T:",
                        SE->src_line, SE->src_level, SE->T.nolines);
                for (int r = 0; r < SE->T.nolines; r++)
                    fprintf(stderr, " %d:[%d,%d]",
                            SE->T.pos[r], SE->T.low[r], SE->T.upp[r]);
                fprintf(stderr, "\nSJT-local of=%d rf=%d\n",
                        OutletForced_local(A, &SE->T, l->sk + 1),
                        ReflForced_local(A, &SE->T, l->sk + 1));
            }
            fprintf(stderr, "COND:");
            for (int q = 0; q <= DEPTH_MAX; q++)
                fprintf(stderr, " %d:(%d,%d)", q, cond_n[q], cond_m[q]);
            fprintf(stderr, "\nSYMSTACK n=%d:", nsyms);
            for (int q = 0; q < nsyms; q++)
                fprintf(stderr, " %d/L%d", syms[q].src_line, syms[q].src_level);
            fprintf(stderr, "\n");
            char pf[640], af[640];
            snprintf(pf, sizeof(pf), "%s/sfail-%ld.present", canddir, g_rej_sym);
            snprintf(af, sizeof(af), "%s/sfail-%ld.axle", canddir, g_rej_sym);
            FILE *C = fopen(cand, "r"), *O = fopen(pf, "w");
            if (C && O) { int ch; while ((ch = fgetc(C)) != EOF) fputc(ch, O); }
            if (C) fclose(C);
            if (O) fclose(O);
            write_axle_file(A, af);
        }
    }
    else if (l->kind == K_R) g_rej_red++;
    if (N < s->cnt + 2) { tr("probe-rej", -1, s->cnt - 1, l->kind, l->lvl); s->cnt--; return 0; }
    fprintf(stderr, "unexpected error beyond placeholder: %s\n", hint);
    exit(9);
}

/* ── 闭包优先（GEN_CLOFIRST 门控）：细分前按当前激活全序枚举前 CLO_B 个
 * 可行候选，判定其孩子轴能否被"下一行立即闭合"（R：--redbatch 权威批量；
 * S：本地 OF/RF 扫描活跃对称源），命中者按原相对序提前——稳定划分而非
 * 跳选。证据：RSST d9/d10 基座节点子枚举为闭包分支先行（C(1,-5)→R、
 * C(4,-5)→R、C(2,+8)→H、C(3,+8)→H 先于深分支）。注意：提前打乱原全序，
 * 本模式下搜索不再完备（IMPOSSIBLE 须默认模式复核）；FOUND 正确性不受
 * 影响（每行仍经对抗器逐行验收）。 ── */
#define CLO_B 48
static int clofirst_on = -1;

static bool seek_clofirst_child(const axle *A,
                                const int *last_n, const int *last_m,
                                int *pn, int *pm)
{
    if (clofirst_on < 0) clofirst_on = getenv("GEN_CLOFIRST") != NULL;
    if (!clofirst_on || rnd_on > 0) return false;
    int d = A->low[0];
    static axle ch[CLO_B];
    static int cni[CLO_B], cmi[CLO_B];
    unsigned char clo[CLO_B];
    memset(clo, 0, sizeof(clo));
    int K = 0;
    for (int s = 0; s < CLO_B; s++) {
        int n, m;
        if (!pick_next_ext(A, *last_n, *last_m, s, &n, &m)) break;
        cni[K] = n; cmi[K] = m;
        ch[K] = apply_c(A, n, m);
        K++;
    }
    if (!K) return false;
    /* S 立即可闭合（本地免费） */
    for (int i = 0; i < K; i++)
        for (int q = 0; q < nsyms && !clo[i]; q++)
            for (int k = 0; k < d && !clo[i]; k++)
                for (int e = 0; e < 2 && !clo[i]; e++)
                    clo[i] = (e ? ReflForced_local(&ch[i], &syms[q].T, k + 1)
                                : OutletForced_local(&ch[i], &syms[q].T, k + 1)) ? 1 : 0;
    /* R 可约（--redbatch 单次批量） */
    {
        char listp[600], af[600], cmd[1200], buf[256];
        snprintf(listp, sizeof(listp), "%s/_axrc%s", canddir, SCR);
        FILE *L = fopen(listp, "w");
        if (L) {
            int bad = 0;
            for (int i = 0; i < K && !bad; i++) {
                snprintf(af, sizeof(af), "%s/_axrq-%d%s", canddir, i, SCR);
                if (write_axle_file(&ch[i], af) < 0) bad = 1;
                else fprintf(L, "%s\n", af);
            }
            fclose(L);
            if (!bad) {
                snprintf(cmd, sizeof(cmd), "%s --redbatch %s", BC_ABS, listp);
                FILE *Q = popen(cmd, "r");
                if (Q) {
                    for (int i = 0; i < K && fgets(buf, sizeof(buf), Q); ) {
                        int v = -1;
                        if (sscanf(buf, "RV_RED %d", &v) == 1) {
                            if (v == 1) {
                                clo[i] = 1;
                                mkey ak = axle_sig(&ch[i], 0x24AC1EULL);
                                qcent *qe = qc_slot(ak);
                                if (!qe) qe = qc_insert(ak, d);
                                if (qe) qe->red = 1;
                            }
                            i++;
                        }
                    }
                    pclose(Q);
                }
            }
            for (int i = 0; i < K; i++) {
                snprintf(af, sizeof(af), "%s/_axrq-%d%s", canddir, i, SCR);
                unlink(af);
            }
            unlink(listp);
        }
    }
    for (int i = 0; i < K; i++)
        if (clo[i]) { *pn = cni[i]; *pm = cmi[i]; return true; }
    return false;
}

static int build_loop(int d, pseq *s)
{
    axle root;
    axle_init(&root, d);
    nsyms = 0;
    memset(cond_n, 0, sizeof(cond_n));
    memset(cond_m, 0, sizeof(cond_m));

    int top = 0;
    g_top = 0;
    memset(&stk2[0], 0, sizeof(stk2[0]));
    stk2[0].cur = root;
    stk2[0].depth = 0;
    stk2[0].cnt_mark = 0;
    stk2[0].sym_mark = 0;
    memcpy(stk2[0].cn0, cond_n, sizeof(stk2[0].cn0));
    memcpy(stk2[0].cm0, cond_m, sizeof(stk2[0].cm0));

    char cand[512], hint[1024];
    snprintf(cand, sizeof(cand), "%s/pgen-%d%s", canddir, d, SCR);

    while (top >= 0) {
        frame *F = &stk2[top];
        g_top = top;
        if (trace_on < 0) trace_on = getenv("GEN_TRACE") != NULL;
        if (trace_on)
            fprintf(stderr, "[HEAD] top=%d cnt=%d depth=%d sd%d rd%d\n",
                    top, s->cnt, F->depth, F->s_done, F->r_done);
        int accepted = 0;
        if (g_probes / 500 != (g_probes + 1) / 500) {
            fprintf(stderr, "[prog] probes=%ld accepts=%ld maxlen=%d top=%d depth=%d len=%d | rej H1=%ld H2=%ld S=%ld R=%ld | memo hit=%ld miss=%ld\n",
                    g_probes + 1, g_accepts, g_maxlen, top, F->depth, s->cnt,
                    g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red,
                    g_memo_hit, g_memo_miss);
        }

        /* 子层失败返回：撤销本层最后的 C 行（[D] 同层链中相邻 C 行之间
         * 必须夹一个已成功的子断言，级差恰 1），然后在 ¬c 轴上重走处置。 */
        if (F->sub_failed) {
            F->sub_failed = 0;
            tr("restore-preC", top, F->pre_c_cnt, s->cnt, F->depth);
            s->cnt = F->pre_c_cnt;
            nsyms = F->pre_sym;
            F->cur = F->pre_axle;   /* 轴随 C 行一并回退，保持与文件重放一致 */
            memcpy(cond_n, F->pre_cn, sizeof(cond_n));   /* cond 同回滚（rv 的
             * cond 只由文件前缀决定——残值会伪造/污染对称源 T） */
            memcpy(cond_m, F->pre_cm, sizeof(cond_m));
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
            int pr = probe_line(d, s, &l, &F->cur, cand, hint, sizeof(hint));
            if (pr == 2) return 1;
            if (pr == 1) accepted = 1;
            else memo_add(sk);           /* 记录拒绝 */
        }
        if (accepted) {
            /* 对照 rv main：处置行完成后先收缩 sym 栈、后 lev--——删除条件是
             * src_level >= 处置行层级（递减前），即 rv 的 nolines-1 >= lev；
             * 源记录只存活到其所在层的链闭合。 */
            while (nsyms > 0 && syms[nsyms - 1].src_level >= F->depth)
                nsyms--;
            top--;
            continue;
        }

        /* --- 节点级查询缓存槽（R 判定与 L_d 矩阵共用，按轴签名） --- */
        qcent *qe = NULL;
        {
            mkey ak = axle_sig(&F->cur, 0x24AC1EULL);
            qe = qc_slot(ak);
            if (!qe) qe = qc_insert(ak, d);
        }

        /* --- R 可约叶（权威查询 --reducible；结果按轴签名缓存） ---
         * 查询死亡（rv Reduce 爆 MAXASTACK=5 栈，exit42，d8 实测高频）返回
         * -1：按轴签名缓存 QC_RED_UNSAFE 哨兵杜绝重复爆栈——同一不安全轴
         * 只炸一次；语义上等同"不可约"处置（该轴放弃 R 闭合）。 */
        if (!F->r_done) {
            F->r_done = 1;
            int red = ab_no_rpred ? 1 : QC_RED_UNKNOWN;
            if (!ab_no_rpred && qe && qe->red == QC_RED_UNKNOWN) {
                red = query_reducible(&F->cur, scr("_axr.tmp"));
                if (red >= 0) qe->red = red;
                else qe->red = QC_RED_UNSAFE;
            } else if (!ab_no_rpred && qe) {
                red = qe->red;
            }
            if (red == QC_RED_UNSAFE) red = 0;
            if (red == 1) {
                pline l = { .lvl = F->depth, .kind = K_R };
                int pr = probe_line(d, s, &l, &F->cur, cand, hint, sizeof(hint));
                if (pr == 2) return 1;
                if (pr == 1) accepted = 1;
                else if (getenv("GEN_DBG")) {
                    fprintf(stderr, "RJ-RED line=%d depth=%d hint=%.50s AX:",
                            s->cnt + 3, F->depth, hint);
                    for (int q = 1; q <= 5 * d; q++) {
                        if (F->cur.low[q] == 5 && F->cur.upp[q] == INFTY) continue;
                        fprintf(stderr, " %d:%d", q, F->cur.low[q]);
                        if (F->cur.low[q] != F->cur.upp[q])
                            fprintf(stderr, "%c", F->cur.upp[q] == INFTY ? '+' : '0' + F->cur.upp[q]);
                    }
                    fprintf(stderr, "\n");
                }
            }
        }
        if (accepted) {
            /* R 处置同样触发 sym 收缩（rv main 对 S/R/H 一视同仁） */
            while (nsyms > 0 && syms[nsyms - 1].src_level >= F->depth)
                nsyms--;
            top--;
            continue;
        }

        /* --- H 毂盖叶（L_d 全矩阵缓存查询 + 配对 DP 最优覆盖：
         * v=L_d(A,·,·) 与对抗器同源必过 (H1)；(H2) 预算不过则此叶不可行 → 细分。
         * 各深度（含根）皆可尝试：链尾轴的 H 也是合法终局处置 --- */
        if (!ab_no_h && qe) {
            char axfile[512];
            snprintf(axfile, sizeof(axfile), "%s/_axq-%d%s", canddir, F->depth, SCR);
            write_axle_file(&F->cur, scr("_axlast"));   /* 现场留档（最后尝试的轴） */
            if (qe->mtx[0] < 0 &&
                query_ld_matrix(&F->cur, d, qe->mtx, axfile) != 0)
                qe->mtx[0] = -1;                    /* 失败不缓存，下次重试 */
            if (qe->mtx[0] >= 0) {
                hubcap H;
                long total = 0;
                if (build_hubcap(d, qe->mtx, &H, &total) == 0) {
                    pline l = { .lvl = F->depth, .kind = K_H };
                    l.ntri = H.ntri;
                    for (int i = 0; i < H.ntri; i++) { l.x[i] = H.x[i]; l.y[i] = H.y[i]; l.v[i] = H.v[i]; }
                    if (getenv("GEN_DBG")) {
                        long vsum = 0;
                        for (int i = 0; i < H.ntri; i++) vsum += H.v[i];
                        fprintf(stderr, "[H-try] depth=%d total=%ld vsum=%ld tri=[", F->depth, total, vsum);
                        for (int i = 0; i < H.ntri; i++)
                            fprintf(stderr, "(%d,%d,%d)%s", H.x[i], H.y[i], H.v[i], i + 1 < H.ntri ? " " : "");
                        fprintf(stderr, "]\n");
                    }
                    /* v 与对抗器同源，(H1)(H2) 应必过；probe_line 仍执行：前缀确认 + 双验收 */
                    int pr = probe_line(d, s, &l, &F->cur, cand, hint, sizeof(hint));
                    if (pr == 2) return 1;
                    if (pr == 1) accepted = 1;
                }
                /* 预算超限或意外被拒：此叶不可行 → 落入细分 */
            }
        }
        if (accepted) {
            /* H 处置同样触发 sym 收缩（rv main 对 S/R/H 一视同仁） */
            while (nsyms > 0 && syms[nsyms - 1].src_level >= F->depth)
                nsyms--;
            top--;
            continue;
        }

        /* --- 细分（C 行展开子层） --- */
        int n = 0, m = 0;
        int dmax_eff = ab_depth_max < 0 ? DEPTH_MAX : ab_depth_max;
        /* MAXSYM 保护（对照 rv CheckCondition）：本行若会被记录为对称源
         * （路径条件全 fan-free）且活跃 sym 已达 50，对抗器会 Error exit
         * ——生成器必须避免写出这样的 C 行，视同无细分可选。 */
        bool sym_full = false;
        {
            bool good = true;
            for (int i = 0; i <= F->depth; i++)
                if (cond_n[i] <= 0 || cond_n[i] > 2 * d) { good = false; break; }
            if (good && nsyms >= MAXSYM_ACTIVE) sym_full = true;
        }
        bool sought = false;
        if (!sym_full && F->depth < dmax_eff)
            sought = seek_clofirst_child(&F->cur, &F->last_n, &F->last_t, &n, &m);
        if (F->depth >= dmax_eff || sym_full ||
            (!sought && !pick_next_auto(&F->cur, F->last_n, F->last_t, &n, &m))) {
            tr("exhaust-cut", top, F->cnt_mark, s->cnt, F->depth);
            s->cnt = F->cnt_mark;          /* 整枝回溯 */
            nsyms = F->sym_mark;
            memcpy(cond_n, F->cn0, sizeof(cond_n));   /* 本层全部 C 的 cond
             * 效果一并回退（剪行后验证器重放不再有这些条件） */
            memcpy(cond_m, F->cm0, sizeof(cond_m));
            top--;
            if (top >= 0) stk2[top].sub_failed = 1;
            continue;
        }
        F->last_n = n; F->last_t = m;
        F->pre_c_cnt = s->cnt;             /* C 行写入前标记（子层失败时撤销到此处） */
        F->pre_sym = nsyms;
        F->pre_axle = F->cur;              /* 轴快照（撤销时与 C 行一并回退） */
        memcpy(F->pre_cn, cond_n, sizeof(F->pre_cn));   /* cond 快照（同上） */
        memcpy(F->pre_cm, cond_m, sizeof(F->pre_cm));
        /* sym 候选记录（对照 rv CheckCondition cond 数组语义）：
         * 记录发生在本行条件写入 cond[depth] 之前（rv 同序，读旧槽位）。 */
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
        /* 链推进到新轴（¬c）：三类叶对新轴须重新可用——呈现的终局处置
         * 正是"链尾轴上的 R/H/S"（如 present11 的 L0 R）；S 扫描游标一并
         * 归零，已拒候选由叶级 memo 按轴签名缓存跳过，不产生重复 probe。 */
        F->s_done = 0;
        F->r_done = 0;
        F->sym_idx = 0;
        F->sv_k = 0;
        F->sv_e = 0;
        top++;
        memset(&stk2[top], 0, sizeof(stk2[top]));
        stk2[top].cur = AP;
        stk2[top].depth = F->depth + 1;
        stk2[top].cnt_mark = s->cnt;
        tr("push", top, stk2[top].cnt_mark, s->cnt, F->depth);
        stk2[top].sym_mark = nsyms;
        memcpy(stk2[top].cn0, cond_n, sizeof(stk2[top].cn0));
        memcpy(stk2[top].cm0, cond_m, sizeof(stk2[top].cm0));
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
    snprintf(SCR, sizeof(SCR), ".%d", (int)getpid());
    ablation_init();

    int ds[8], nd = 0;
    if (strcmp(argv[1], "all") == 0)
        for (int d = dmin; d <= dmax; d++) ds[nd++] = d;
    else
        ds[nd++] = atoi(argv[1]);

    char cand[512], hint[1024];
    (void)hint; (void)cand;
    for (int k = 0; k < nd; k++) {
        int d = ds[k];
        pseq S = {0};
        if (build_loop(d, &S)) {
            char finalcand[512];
            snprintf(finalcand, sizeof(finalcand), "%s/pgen-%d%s", canddir, d, SCR);
            if (final_acceptance(finalcand) != 0) {
                printf("FOUND-REJECTED-BY-ORIGINAL d=%d：verify_rv 通过但原版 discharge 拒绝"
                       "——对抗库语义分歧事故，非搜索失败，如实上报\n", d);
                return 3;
            }
            printf("FOUND d=%d -> %s（双验收通过：verify_rv + 原版 discharge）\n",
                   d, canddir);
        } else {
            printf("NOT_FOUND(策略未完备) d=%d\n", d);
        }
        printf("[stats] probes=%ld accepts=%ld maxlen=%d | rej H1=%ld H2=%ld S=%ld R=%ld\n",
               g_probes, g_accepts, g_maxlen, g_rej_h1, g_rej_h2, g_rej_sym, g_rej_red);
    }
    return 0;
}
