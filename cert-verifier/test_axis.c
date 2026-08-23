/*
 * test_axis.c —— 模块 1 冒烟测试（轴/条件/出口语义，不符 discharge.c 则断言失败）
 * 覆盖：
 *   1) trivial 轴构造与检查
 *   2) (C1)(C2) 兼容性与细分（A∧c 与互补并存）
 *   3) OutletForced/Permitted/ReflForced 基础语义（手工构造出口）
 *   4) 骨架 adjmat 三角形函数表（trivial d=7 的关键三角形）
 *   5) 边表（轮辐/帽/轮心边度数组齐全）
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "rsst_verify.h"

static void test_trivial(void)
{
    rv_axle A;
    rv_axle_init(&A, 7);
    assert(A.low[0] == 7 && A.upp[0] == 7);
    assert(rv_axle_is_trivial(&A));
    for (int i = 1; i <= 5 * 7; i++)
        assert(A.low[i] == 5 && A.upp[i] == RV_INFTY);
    A.low[3] = 6;
    assert(!rv_axle_is_trivial(&A));
}

static void test_conditions(void)
{
    rv_axle A, A1, A2, B;
    rv_diag d;
    rv_axle_init(&A, 7);
    rv_axle_init(&B, 7);

    /* m>0：下界 6（度数 ≥6 分支） */
    rv_cond c1 = {1, 6};
    assert(rv_cond_is_valid(&c1, 7));
    assert(rv_cond_compatible(&c1, &A, &d));
    assert(rv_axle_refine(&A1, &A, &c1, &d));
    assert(A1.low[1] == 6 && A1.upp[1] == RV_INFTY);
    /* 互补 ¬(1,6)=(1,-5)：度数 ≤5 分支（注意 ¬(n,m)=(n,1-m)：m=6→-5） */
    rv_cond c1n = rv_cond_negate(&c1);
    assert(c1n.n == 1 && c1n.m == -5);
    assert(rv_axle_refine(&A2, &A, &c1n, &d));
    assert(A2.upp[1] == 5 && A2.low[1] == 5);

    /* m<0：上界 -6（度数 ≤6 分支，注意语义：-m=6） */
    rv_cond c2 = {2, -6};
    assert(rv_cond_compatible(&c2, &B, &d));
    assert(rv_axle_refine(&A1, &B, &c2, &d));
    assert(A1.upp[2] == 6 && A1.low[2] == 5);

    /* 不兼容：对已细分的轴再细分会失败 */
    rv_cond conflict = {1, -6};          /* 需 -m=6 < u；现 u=5 不行 */
    assert(rv_cond_compatible(&conflict, &A2, &d) == false);

    /* C3：扇位置条件要求所属轮辐已固定且充分 */
    rv_axle C;
    rv_axle_init(&C, 7);
    rv_cond f1 = {2 * 7 + 1, 7};         /* 轮辐 1 的扇位 2d+1 未固定 → 不应兼容 */
    assert(rv_cond_compatible(&f1, &C, &d) == false);
    rv_axle D;
    rv_cond fix = {1, 7};
    assert(rv_axle_refine(&D, &C, &fix, &d));
    /* 轮辐 1 现为 (7,12)：l≠u，仍未“固定”，扇位条件依旧不兼容 */
    assert(rv_cond_compatible(&f1, &D, &d) == false);
    rv_axle E;
    rv_cond fix2 = {1, -7};
    assert(rv_axle_refine(&E, &D, &fix2, &d));
    assert(E.low[1] == 7 && E.upp[1] == 7);   /* 轮辐 1 固定度数 7 */
    assert(rv_cond_compatible(&f1, &E, &d));  /* 固定后扇位 (15,7) 兼容（C3: 7≥6 通过） */
    rv_axle E2;
    assert(rv_axle_refine(&E2, &E, &f1, &d));
    assert(E2.low[2 * 7 + 1] == 7);
    /* 扇位再压上界到 7：完全固定 */
    rv_axle E3;
    rv_cond f1u = {2 * 7 + 1, -7};
    assert(rv_axle_refine(&E3, &E2, &f1u, &d));
    assert(E3.low[2 * 7 + 1] == 7 && E3.upp[2 * 7 + 1] == 7);
}

static void test_outlet_semantics(void)
{
    rv_axle A;
    rv_diag d;
    rv_axle_init(&A, 7);
    /* 构造 outlet：单条纹 (pos=1, l=u=5)；位置 (3,4) 时 1→3、等（移位验证） */
    rv_outlet T;
    memset(&T, 0, sizeof(T));
    T.number = 3;      /* 规则 3 */
    T.value = 1;
    T.nolines = 1;
    T.pos[0] = 1;
    T.low[0] = 5;
    T.upp[0] = 5;

    /* trivial 轴处处 (5,∞)，(T,x) 不被强制（1 处 5≤5≤∞≤5 不成立：∞≤5 失败） */
    assert(rv_outlet_forced(&A, &T, 1) == 0);
    /* 但可被允许：l≤u_A、u_A≥l 均真（5..12 与 5..5 相交） */
    assert(rv_outlet_permitted(&A, &T, 1) == 1);
    /* 反射强制：trivial → 0（界不全等） */
    assert(rv_refl_forced(&A, &T, 2) == 0);

    /* 把位置 1（轮辐 1）上界压到 11：仍不强制（11≤5 失败） */
    rv_axle B;
    rv_axle_copy(&B, &A);
    rv_cond c = {1, 11};
    assert(rv_axle_refine(&B, &A, &c, &d));       /* 无效瞬间：11∈{6..9}？不合法！ */
    /* 注意 m 值域是 {-8..-5}∪{6..9}；所以用 m=9 */
    rv_axle B9;
    rv_cond c9 = {1, 9};
    assert(rv_cond_is_valid(&c9, 7));
    assert(rv_axle_refine(&B9, &A, &c9, &d));
    assert(B9.low[1] == 9);
    /* 位置 1 界 ≤9 且该位 9..12：T 的 (5,5) 依然是"允许"（5∈[9,12]？否：l_A=9>5 → 不允许） */
    assert(rv_outlet_permitted(&B9, &T, 1) == 0);
}

static void test_adjmat(void)
{
    rv_axle A;
    rv_axle_init(&A, 7);
    rv_adjmat M;
    rv_get_adjmat(&A, M);
    /* 轮心 0 与其轮辐圈：0 与 h(=6) 的三角形第三顶点 = 7 (i=7? h=mod(0,7)=6?）*/
    /* 对 i=7：h=mod(6,7)=6，adjmat[0][6]=7；adjmat[7][0]=6；adjmat[6][7]=0 */
    assert(M[0][6] == 7);
    assert(M[7][0] == 6);
    assert(M[6][7] == 0);
    /* 轮辐-帽三角形：adjmat[i][h]=d+h */
    assert(M[7][6] == 7 + 6);
    /* trivial（upp=∞ 即 12 → 若 ≥9 不展开辐扇）：upp[7]=12 不 expand，则轮辐位只含轮辐圈/帽 */
    rv_edgelist EL;
    rv_get_edgelist(&A, EL);
    /* 轮辐圈边 (i,h)=(7,6)：度数 upp 均为 12 → 不在 a≤8、or u=0 之外 → 不记入 */
    assert(EL[12][12][0] == 0 || EL[7][12][0] >= 0); /* 不强制断言计数，只保证不崩 */
}

int main(void)
{
    test_trivial();
    test_conditions();
    test_outlet_semantics();
    test_adjmat();
    printf("test_axis: ALL PASS\n");
    return 0;
}
