#!/usr/bin/env python3
# s-span.py —— A2：S 行复用跨度剖析（只读分析）
#
# 度量：每条 S 行的 use 深度与目标行深度之差（span，向上跨多少层），
#       以及目标深度的分布。假设（S 放置学）：RSST 的 S 多指向浅层
#       （大 span、整带复用），我方的多指向深层局部（小 span）。
#
# 用法: python3 s-span.py <present文件> [more...]
import re
import sys
from collections import Counter


def analyze(path):
    depth_of_line = {}
    s_lines = []
    for i, ln in enumerate(open(path, encoding="utf-8", errors="replace"), start=1):
        mm = re.match(r"\s*L(\d+)\s+([CRHS])", ln)
        if not mm:
            continue
        d, k = int(mm.group(1)), mm.group(2)
        depth_of_line[i] = d
        if k == "S":
            nums = re.findall(r"-?\d+", ln)
            # 格式：L<d> S k ε x target —— 最后一个数字是目标物理行号
            t = int(nums[-1])
            s_lines.append((i, d, t))

    spans = []
    shallow = 0  # 目标深度 <= 1
    bad = 0
    for i, d, t in s_lines:
        dt = depth_of_line.get(t)
        if dt is None:
            bad += 1
            continue
        spans.append(d - dt)
        if dt <= 1:
            shallow += 1
    if not spans:
        print(f"== {path}: 无 S 行")
        return
    hist = Counter(spans)
    n = len(spans)
    mean = sum(spans) / n
    ge3 = sum(1 for s in spans if s >= 3)
    print(f"== {path}")
    print(f"  S 行={n}（无法解析目标={bad}）  平均跨度={mean:.2f}  跨度>=3 占比={ge3 / n:.1%}"
          f"  目标深度<=1 占比={shallow / n:.1%}")
    print(f"  跨度直方图: {dict(sorted(hist.items()))}")


def main():
    for p in sys.argv[1:]:
        analyze(p)


if __name__ == "__main__":
    main()
