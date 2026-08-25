#!/usr/bin/env python3
# cmp-axles.py —— 叶闭合轴状态指纹对比（只读分析）
# 用法: python3 cmp-axles.py <present文件> ...
# 沿链重构叶侧轴（初始 [5,12]，+m→low=m，−m→upp=m），按 (叶型, 链长桶)
# 聚合：各位置类的 ≤5 界数、≥7 逃逸数、自由位数的均值。
import re
import sys
from collections import Counter, defaultdict


def parse(path):
    deg = None
    rows = []
    for ln in open(path, encoding="utf-8", errors="replace"):
        if deg is None:
            dm = re.match(r"^Degree\s+(\d+)", ln)
            if dm:
                deg = int(dm.group(1))
                continue
        mm = re.match(r"^\s*L(\d+)\s+(\S)(.*)$", ln)
        if not mm:
            continue
        lvl, kind, rest = int(mm.group(1)), mm.group(2), mm.group(3)
        n = m = None
        if kind == "C":
            cm = re.match(r"\s+(\d+)\s+(-?\d+)", rest)
            if cm:
                n, m = int(cm.group(1)), int(cm.group(2))
        rows.append((lvl, kind, n, m))
    return deg, rows


def cls_of(n, d):
    return 0 if n <= d else (1 if n <= 2 * d else 2)


def profile(path):
    deg, rows = parse(path)
    NP = 5 * deg
    # 栈式轴演化：axles[l] = 进入第 l 层时的轴（list of [lo,hi]*NP）
    init = [[5, 12] for _ in range(NP + 1)]
    axles = [dict(init)]
    stats = defaultdict(list)
    for lvl, kind, n, m in rows:
        del axles[lvl + 1:]
        cur = [row[:] for row in axles[lvl]]
        if kind == "C":
            if m > 0:
                cur[n - 1][0] = m          # 子侧 low=m
            else:
                cur[n - 1][1] = -m         # 子侧 upp=-m
            axles.append(cur)
            continue
        # 叶：统计当前轴指纹
        small = [0, 0, 0]
        esc = [0, 0, 0]
        free = [0, 0, 0]
        for i in range(1, NP + 1):
            c = cls_of(i, deg)
            lo, hi = cur[i]
            if hi <= 5:
                small[c] += 1
            elif lo >= 7:
                esc[c] += 1
            elif lo > 5 or hi < 12:
                free[c] += 1   # 有界但非极端
            else:
                free[c] += 1
        bucket = min(kind + str((len(stats) and 0)), "")  # placeholder
        stats[kind].append({
            "len": sum(1 for _ in range(len(rows))) and len([1]),
            "small": small, "esc": esc,
            "chain": len([1]),
        })
        # 记录链长需要重走——直接在此维护链长栈更简单；见下方 v2
    return deg, rows


def profile2(path):
    """v2：带链长与完整统计。"""
    deg, rows = parse(path)
    NP = 5 * deg
    axles = [[[5, 12] for _ in range(NP + 1)]]
    chainlens = [0]
    out = defaultdict(list)
    for lvl, kind, n, m in rows:
        del axles[lvl + 1:]
        del chainlens[lvl + 1:]
        cur = [row[:] for row in axles[lvl]]
        cl = chainlens[lvl]
        if kind == "C":
            if m > 0:
                cur[n - 1][0] = m
            else:
                cur[n - 1][1] = -m
            axles.append(cur)
            chainlens.append(cl + 1)
            continue
        small = [0, 0, 0]
        esc = [0, 0, 0]
        oth = [0, 0, 0]
        for i in range(1, NP + 1):
            c = cls_of(i, deg)
            lo, hi = cur[i]
            if hi <= 5:
                small[c] += 1
            elif lo >= 7:
                esc[c] += 1
            else:
                oth[c] += 1
        out[kind].append({"len": cl, "small": small, "esc": esc, "oth": oth})
    return {"deg": deg, "leaves": out}


def avg(xs):
    return f"{sum(xs)/len(xs):.1f}" if xs else "-"


def report(path):
    r = profile2(path)["leaves"]
    print("=" * 72)
    print(path.split("/")[-1])
    for kind in ("H", "R", "S"):
        lv = r.get(kind, [])
        if not lv:
            continue
        short = [x for x in lv if x["len"] <= 6]
        long_ = [x for x in lv if x["len"] >= 7]
        for name, grp in (("链长≤6", short), ("链长≥7", long_)):
            if not grp:
                continue
            sm_spk = avg([x["small"][0] for x in grp])
            sm_hub = avg([x["small"][1] for x in grp])
            sm_fan = avg([x["small"][2] for x in grp])
            es_spk = avg([x["esc"][0] for x in grp])
            es_hf = avg([x["esc"][1] + x["esc"][2] for x in grp])
            ot = avg([sum(x["oth"]) for x in grp])
            print(f"  {kind}×{len(grp):>5} [{name}] 均≤5界: 轮辐{sm_spk} 帽{sm_hub} 扇{sm_fan}"
                  f" | 均≥7逃逸: 轮辐{es_spk} 帽扇{es_hf} | 其余{ot}")


if __name__ == "__main__":
    for p in sys.argv[1:]:
        report(p)
