#!/usr/bin/env python3
# analyze-present.py —— 呈现文件结构画像（只读分析，供冗余归因）
# 用法: python3 analyze-present.py <file> [more files...]
# 输出每文件的：行型分布、层级分布、条件(位置类×符号×值)分布、毂盖形态、叶统计
import re
import sys
from collections import Counter


def profile(path):
    kinds = Counter()
    levels = Counter()
    conds = []          # (level, pos_class, sign, m)
    hubcaps = []        # (ntri, npair, nloop, values)
    rs = sc = hc = 0
    maxlvl = 0
    for ln in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"^\s*L(\d+)\s+(\S)", ln)
        if not m:
            continue
        lv = int(m.group(1))
        k = m.group(2)
        maxlvl = max(maxlvl, lv)
        levels[lv] += 1
        if k == "C":
            mm = re.match(r"^\s*L\d+\s+C\s+(\d+)\s+(-?\d+)", ln)
            if mm:
                n, mv = int(mm.group(1)), int(mm.group(2))
                deg = DEG[0]
                cls = "S" if n <= deg else ("H" if n <= 2 * deg else "F")
                conds.append((lv, cls, "+" if mv > 0 else "-", abs(mv)))
            kinds["C"] += 1
        elif k == "R":
            rs += 1; kinds["R"] += 1
        elif k == "S":
            sc += 1; kinds["S"] += 1
        elif k == "H":
            hc += 1; kinds["H"] += 1
            tri = re.findall(r"\((\d+),(\d+),(-?\d+)\)", ln)
            npair = sum(1 for a, b, v in tri if a != b)
            hubcaps.append((len(tri), npair, len(tri) - npair))
    return {
        "path": path, "kinds": kinds, "levels": levels,
        "conds": conds, "hubcaps": hubcaps,
        "maxlvl": maxlvl, "total": sum(kinds.values()),
    }


DEG = [None]


def main():
    files = sys.argv[1:]
    deg = int(sys.argv[1]) if False else None
    # 度数从 Degree 行读取
    profiles = []
    for f in files:
        for ln in open(f, encoding="utf-8", errors="replace"):
            dm = re.match(r"^Degree\s+(\d+)", ln)
            if dm:
                DEG[0] = int(dm.group(1))
                break
        p = profile(f)
        profiles.append(p)

    for p in profiles:
        print("=" * 72)
        print(p["path"], " 总行数:", p["total"], " 最深层:", p["maxlvl"])
        print("行型:", dict(sorted(p["kinds"].items())))
        print("层级:", {k: p["levels"][k] for k in sorted(p["levels"])})
        cc = Counter((c[1], c[2]) for c in p["conds"])
        print("条件位置×符号:", dict(sorted(cc.items())))
        cv = Counter(c[2] + str(c[3]) for c in p["conds"])
        print("条件值:", dict(sorted(cv.items(), key=lambda x: (x[0][0], int(x[0][1:])))))
        cl = Counter(c[0] for c in p["conds"])
        print("条件的层分布:", dict(sorted(cl.items())))
        if p["hubcaps"]:
            ntri_avg = sum(h[0] for h in p["hubcaps"]) / len(p["hubcaps"])
            npair = sum(h[1] for h in p["hubcaps"])
            nloop = sum(h[2] for h in p["hubcaps"])
            print(f"毂盖数:{len(p['hubcaps'])} 平均三元组:{ntri_avg:.2f} 配对总数:{npair} 环总数:{nloop}")


if __name__ == "__main__":
    main()
