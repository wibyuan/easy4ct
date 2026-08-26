#!/usr/bin/env python3
# replay-axis.py —— 从呈现文件重放轴状态并统计帧内候选轨道数（只读分析）
#
# 用途：候选 #001（轨道代表过滤）的 c 值先验测量 + Stage A1 的轴状态提取地基。
# 纪律：本脚本是对 discharge.c 语义的只读二次推导，属线索级工具；
#       一切可约性/毂盖判定权威在 cert-verifier 与原版程序，本脚本不产出任何判定。
#
# 语义来源（rsst/code/discharge.c，逐条对照）：
#   初始化   L216-219: low[0]=upp[0]=deg; low[1..5d]=5, upp[1..5d]=INFTY
#   条件校验 L360-367: m∈{-8..-5}∪{6..9}; 扇位(n>2d)须所属轮辐钉死(low==upp)且 low>=j+4,
#              其中 j=(n-1)//d, i=(n-1)%d+1
#   分支语义 L368-378: +m: 需 low<m<=upp; 当前层 upp=m-1, 子层 low=m
#                     -m: 需 low<=-m<upp; 当前层 low=1-m, 子层 upp=-m
#   树结构   主循环: C 行 lev++（子侧下行），R/H/S 后 lev--（回到累积否定后的父层）
#
# 轨道统计口径：
#   帧 = 重放中每个被创建的节点状态（根 + 每条 C 行的子侧状态）。
#   候选集 C(frame) = 该轴状态下全部合法条件 (n,m)（按上方合法性谓词）。
#   自同构群 = 二面体群 D_d 中保持全部 5d 个位置区间逐点不变者（轮辐/帽环/三个扇环同步作用）。
#   报告量：Σ|C|/Σ|轨道| （probe 加权节省上界）与逐帧比值分布。
#
# 用法: python3 replay-axis.py <present文件> [more...]
import re
import sys


INF = 10 ** 9


def parse(path):
    deg = None
    lines = []
    for ln in open(path, encoding="utf-8", errors="replace"):
        dm = re.match(r"\s*Degree\s+(\d+)", ln)
        if dm:
            deg = int(dm.group(1))
            continue
        mm = re.match(r"\s*L(\d+)\s+([CRHS])\s*(.*)$", ln)
        if mm:
            lines.append((int(mm.group(1)), mm.group(2), mm.group(3).strip()))
            continue
        if "Q.E.D." in ln:
            lines.append((None, "Q", ""))
    if deg is None:
        raise SystemExit(f"{path}: Degree 行缺失")
    return deg, lines


def init_axle(deg):
    return [(5, INF)] * (5 * deg)


def step(axle, deg, n, m):
    """返回 (当前层新轴, 子层新轴)；不检查合法性（输入为已验证呈现）。"""
    cur = list(axle)
    child = list(axle)
    lo, up = cur[n - 1]
    if m > 0:
        cur[n - 1] = (lo, m - 1)
        child[n - 1] = (m, up)
    else:
        cur[n - 1] = (1 - m, up)
        child[n - 1] = (lo, -m)
    return cur, child


def valid_candidates(axle, deg):
    cs = []
    for n in range(1, 5 * deg + 1):
        j = (n - 1) // deg
        lo, up = axle[n - 1]
        if lo >= up:
            continue
        if n > 2 * deg:
            i = (n - 1) % deg + 1
            slo, sup = axle[i - 1]
            if not (slo == sup and slo >= j + 4):
                continue
        for m in range(6, 10):
            if lo < m <= up:
                cs.append((n, m))
        for m in range(-8, -4):
            if lo <= -m < up:
                cs.append((n, m))
    return cs


def _act(g, i, deg):
    k, s = g
    return ((s * (i - 1) + k) % deg) + 1


def aut_gens(axle, deg):
    """返回 D_d 中保持轴不变的生成元（旋转 1 步与一个反射），空表表示平凡群。"""
    idg = [(1, 1), (0, -1)]
    gens = []
    for g in idg:
        ok = True
        for j in range(5):
            base = j * deg
            for i in range(1, deg + 1):
                if axle[base + i - 1] != axle[base + _act(g, i, deg) - 1]:
                    ok = False
                    break
            if not ok:
                break
        if ok:
            gens.append(g)
    return gens


def count_orbits(cands, gens, deg):
    if not cands:
        return 0
    idx = {c: k for k, c in enumerate(cands)}
    parent = list(range(len(cands)))

    def find(a):
        while parent[a] != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    for g in gens:
        for c in cands:
            n, m = c
            j = (n - 1) // deg
            i = (n - 1) % deg + 1
            img = (j * deg + _act(g, i, deg), m)
            k = idx.get(img)
            if k is None:
                continue
            ra, rb = find(idx[c]), find(k)
            if ra != rb:
                parent[ra] = rb
    return len({find(k) for k in range(len(cands))})


def analyze(path):
    deg, lines = parse(path)
    axles = [init_axle(deg)]
    frames = [tuple(axles[0])]
    for lev, k, rest in lines:
        if k == "Q":
            break
        if k != "C":
            continue
        parts = rest.split()
        n, m = int(parts[0]), int(parts[1])
        cur, child = step(axles[lev], deg, n, m)
        axles[lev] = cur
        if lev + 1 < len(axles):
            axles[lev + 1] = child
        else:
            axles.append(child)
        frames.append(tuple(child))

    rows = []
    for fr in frames:
        cs = valid_candidates(fr, deg)
        gens = aut_gens(fr, deg)
        nob = count_orbits(cs, gens, deg)
        rows.append((len(cs), nob))
    tot_c = sum(a for a, _ in rows)
    tot_o = sum(b for _, b in rows)
    br = [(a, b) for a, b in rows if a > 0]
    br_c = sum(a for a, _ in br)
    br_o = sum(b for _, b in br)
    ratios = sorted((a / b if b else float("inf")) for a, b in rows)

    def q(p):
        return ratios[min(int(p * len(ratios)), len(ratios) - 1)]

    print(f"== {path}")
    print(f"  Degree={deg}  帧数={len(frames)}")
    print(f"  全帧: Σ|C|={tot_c}  Σ|轨道|={tot_o}  节省因子={tot_c / tot_o:.3f}" if tot_o else "  空")
    if br:
        print(f"  含候选帧: {len(br)}  Σ|C|={br_c}  Σ|轨道|={br_o}  节省因子={br_c / br_o:.3f}")
        print(f"  逐帧 |C|/|轨道| 分位: p50={q(0.5):.2f} p90={q(0.9):.2f} max={ratios[-1]:.2f}")
    zero = sum(1 for a, _ in rows if a == 0)
    print(f"  零候选帧（已钉死/闭合位型）: {zero}")
    return {"frames": len(frames), "tot_c": tot_c, "tot_o": tot_o}


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    for p in sys.argv[1:]:
        analyze(p)


if __name__ == "__main__":
    main()
