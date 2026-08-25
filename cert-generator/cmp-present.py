#!/usr/bin/env python3
# cmp-present.py —— 呈现文件结构对比（只读分析，供冗余归因）
# 用法: python3 cmp-present.py <fileA> <fileB> [more...]
# 对每个文件输出：
#   1. 各叶型（R/S/H）的"上方条件链"画像：链长、链内符号混合、位置类混合
#   2. 层级×叶型交叉表
#   3. 同层链剖面：每层 C 行数与该层直接闭合叶数的比
import re
import sys
from collections import Counter, defaultdict


def parse(path):
    """返回行列表 [(lvl, kind, n, m, raw)] 与 Degree。"""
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
        rows.append((lvl, kind, n, m, ln.rstrip()))
    return deg, rows


def profile(path):
    deg, rows = parse(path)

    def cls(n):
        if n is None:
            return "?"
        return "S" if n <= deg else ("H" if n <= 2 * deg else "F")

    # 条件链栈：chain[d] = 到当前深度 d 为止的条件列表 [(cls,m)]
    chain = []
    leaf_chain = defaultdict(list)   # kind -> [chain snapshots]
    lvl_kind = Counter()             # (lvl,kind) -> count
    c_at_lvl = Counter()
    prev_lvl = -1
    for lvl, kind, n, m, raw in rows:
        # 回溯到 lvl：截断深层条件
        chain = chain[:lvl]
        if kind == "C":
            c_at_lvl[lvl] += 1
            chain.append((cls(n), m))
            prev_lvl = lvl
            continue
        lvl_kind[(lvl, kind)] += 1
        leaf_chain[kind].append(list(chain))
    return {
        "path": path, "deg": deg, "leaf_chain": leaf_chain,
        "lvl_kind": lvl_kind, "c_at_lvl": c_at_lvl,
    }


def chain_summary(chains):
    out = {}
    lens = Counter(len(c) for c in chains)
    out["链长分布"] = dict(sorted(lens.items()))
    neg = sum(1 for c in chains for _, m in c if m < 0)
    tot = sum(len(c) for c in chains)
    out["链内负条件占比"] = f"{neg}/{tot}" if tot else "0/0"
    fanpos = sum(1 for c in chains for cl, _ in c if cl == "F")
    out["链内扇位占比"] = f"{fanpos}/{tot}" if tot else "0/0"
    tailneg = sum(1 for c in chains if c and c[-1][1] < 0)
    out["链尾为负"] = f"{tailneg}/{len(chains)}"
    return out


def main():
    ps = [profile(p) for p in sys.argv[1:]]
    for p in ps:
        print("=" * 76)
        print(p["path"], " Degree:", p["deg"])
        for kind in ("R", "H", "S"):
            ch = p["leaf_chain"].get(kind, [])
            if not ch:
                continue
            print(f"-- {kind} 叶 ×{len(ch)}")
            for k, v in chain_summary(ch).items():
                print(f"     {k}: {v}")
        print("-- 层级×叶型:")
        lvls = sorted({l for l, _ in p["lvl_kind"]} | set(p["c_at_lvl"]))
        hdr = "  lvl: " + "".join(f"{l:>6}" for l in lvls)
        print(hdr)
        for kind in ("C", "R", "H", "S"):
            row = "".join(
                f"{p['lvl_kind'].get((l, kind), 0) if kind != 'C' else p['c_at_lvl'].get(l, 0):>6}"
                for l in lvls)
            print(f"  {kind:>4}: {row}")


if __name__ == "__main__":
    main()
