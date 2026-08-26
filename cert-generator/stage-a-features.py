#!/usr/bin/env python3
# stage-a-features.py —— 从重放帧提取廉价局部特征，与全量 E 值对齐，
# 检验哪些特征可预测高逃逸势（Stage B #002 谓词候选筛选）。只读分析。
#
# 特征定义（全部 O(d) 本地可算，无需任何判定调用）：
#   pin     = 钉死轮辐数（low==upp）
#   ext_lo  = 下极端钉死数（upp<=5）
#   ext_hi  = 上极端钉死数（low>=8）
#   mid_open= 开放中间态轮辐数（区间含 [6,8] 内部点且未钉死）
#   fans_ok = 可挂扇轮辐数（钉死且 low>=j+4 的 (轮辐,环) 对计数）
# 用法: python3 stage-a-features.py <present> <escape.csv>
import csv
import sys


INF = 10 ** 9


def parse(path):
    deg, lines = None, []
    for ln in open(path, encoding="utf-8", errors="replace"):
        dm = re.match(r"\s*Degree\s+(\d+)", ln) if (re := __import__("re")) else None
        if dm:
            deg = int(dm.group(1))
            continue
        mm = re.match(r"\s*L(\d+)\s+([CRHS])\s*(.*)$", ln)
        if mm:
            lines.append((int(mm.group(1)), mm.group(2), mm.group(3).strip()))
    return deg, lines


def init_axle(deg):
    return [(5, INF)] * (5 * deg)


def step(axle, n, m):
    cur, child = list(axle), list(axle)
    lo, up = cur[n - 1]
    if m > 0:
        cur[n - 1] = (lo, m - 1)
        child[n - 1] = (m, up)
    else:
        cur[n - 1] = (1 - m, up)
        child[n - 1] = (lo, -m)
    return cur, child


def features(axle, deg):
    pin = ext_lo = ext_hi = mid = fans = 0
    for i in range(1, deg + 1):
        lo, up = axle[i - 1]
        pinned = lo == up
        if pinned:
            pin += 1
            if up <= 5:
                ext_lo += 1
            if lo >= 8:
                ext_hi += 1
        else:
            lo2, up2 = max(lo, 6), min(up, 8)
            if lo2 <= up2:
                mid += 1
        for j in range(2, 5):
            if pinned and lo >= j + 4:
                fans += 1
    return {"pin": pin, "ext_lo": ext_lo, "ext_hi": ext_hi,
            "mid": mid, "fans": fans}


def main():
    present, escsv = sys.argv[1], sys.argv[2]
    deg, lines = parse(present)
    axles = [init_axle(deg)]
    frames = [tuple(axles[0])]
    for lev, k, rest in lines:
        if k != "C":
            continue
        p = rest.split()
        n, m = int(p[0]), int(p[1])
        cur, child = step(axles[lev], n, m)
        axles[lev] = cur
        if lev + 1 < len(axles):
            axles[lev + 1] = child
        else:
            axles.append(child)
        frames.append(tuple(child))

    rows = [r for r in csv.reader(open(escsv)) if r[0].isdigit()]
    assert len(rows) == len(frames), f"帧数不匹配 {len(frames)} vs {len(rows)}"

    keys = ["pin", "ext_lo", "ext_hi", "mid", "fans"]
    agg = {k: {} for k in keys}  # k -> {bucket: [qsum, esum]}
    for fr, r in zip(frames, rows):
        q, e = int(r[1]), int(r[2])
        f = features(fr, deg)
        for k in keys:
            b = min(f[k], 9)
            a = agg[k].setdefault(b, [0, 0])
            a[0] += q
            a[1] += e

    print(f"== {present}")
    for k in keys:
        parts = []
        for b in sorted(agg[k]):
            qs, es = agg[k][b]
            parts.append(f"{b}:{es / qs:.3f}" if qs else f"{b}:—")
        print(f"  {k:8s} 分桶→密度: {' '.join(parts)}")


if __name__ == "__main__":
    main()
