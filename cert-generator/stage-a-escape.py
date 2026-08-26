#!/usr/bin/env python3
# stage-a-escape.py —— Stage A1：呈现帧的"单条件逃逸势"测量（只读取证）
#
# 定义：帧 f 的逃逸势 E(f) = #{(n,m) ∈ 合法+m候选 : 接受 (n,m) 后的子轴经
#       权威 --reducible 判定为可约}。E(f)>0 意味着该状态下一发条件即可 R 闭合。
#       H1 预测：RSST 树的工作帧逃逸势显著高于我方树。
#
# 纪律：判定权威 = cert-verifier/verify_rv --reducible（绝对路径调用，
#       cwd=rsst/code，逐次 timeout）；本脚本只采样、写轴文件、记账。
#
# 用法: python3 stage-a-escape.py <present> <outcsv> [max_frames]
import csv
import os
import re
import subprocess
import sys

VERIFY_RV = "/home/wibyu/easy4ct/cert-verifier/verify_rv"
WORKDIR = "/home/wibyu/easy4ct/rsst/code"
INF = 10 ** 9


def parse(path):
    deg, lines = None, []
    for ln in open(path, encoding="utf-8", errors="replace"):
        dm = re.match(r"\s*Degree\s+(\d+)", ln)
        if dm:
            deg = int(dm.group(1))
            continue
        mm = re.match(r"\s*L(\d+)\s+([CRHS])\s*(.*)$", ln)
        if mm:
            lines.append((int(mm.group(1)), mm.group(2), mm.group(3).strip()))
    if deg is None:
        raise SystemExit(f"{path}: Degree 行缺失")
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


def pos_candidates(axle, deg):
    """合法 +m 候选（逃逸假说靶面；−m 不在 v1 测量内）。"""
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
    return cs


def write_axle(fname, deg, axle):
    with open(fname, "w") as f:
        f.write(f"D {deg}\n")
        for k, (lo, up) in enumerate(axle, start=1):
            upc = min(up, 12)
            loc = max(lo, 5)
            if (loc, upc) != (5, 12):
                f.write(f"P {k} {loc} {upc}\n")


def reducible(axle_file):
    try:
        r = subprocess.run(
            [VERIFY_RV, "--reducible", axle_file],
            cwd=WORKDIR, capture_output=True, text=True, timeout=20,
        )
        for ln in r.stdout.splitlines():
            if ln.startswith("RV_RED"):
                return int(ln.split()[1])
        if not hasattr(reducible, "_dbg"):
            reducible._dbg = 0
        if reducible._dbg < 3:
            reducible._dbg += 1
            print(
                f"[FAIL-DBG] exit={r.returncode} "
                f"out={r.stdout[:160]!r} err={r.stderr[:200]!r}",
                flush=True,
            )
        return -1
    except subprocess.TimeoutExpired:
        return -2


def main():
    present, outcsv = sys.argv[1], sys.argv[2]
    max_frames = int(sys.argv[3]) if len(sys.argv) > 3 else 60
    deg, lines = parse(present)
    axles = [init_axle(deg)]
    frames = [(0, tuple(axles[0]))]  # (depth, state)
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
        frames.append((lev + 1, tuple(child)))

    stride = max(1, len(frames) // max_frames)
    sample = frames[::stride][:max_frames]

    tmp = os.path.abspath(outcsv + ".tmpaxle")
    n_calls = n_to = n_red = 0
    with open(outcsv, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["depth", "n_posc", "E", "escaping"])
        for depth, fr in sample:
            cs = pos_candidates(fr, deg)
            esc = []
            for (n, m) in cs:
                _, child = step(fr, n, m)
                write_axle(tmp, deg, child)
                r = reducible(tmp)
                n_calls += 1
                if r == 1:
                    n_red += 1
                    esc.append(f"{n},{m}")
                elif r < 0:
                    n_to += 1
            w.writerow([depth, len(cs), len(esc), ";".join(esc)])
    tot = sum(int(r[2]) for r in csv.reader(open(outcsv)) if r[0].isdigit())
    print(
        f"== {path_short(present)}\n"
        f"  采样帧={len(sample)}/{len(frames)}  +m查询={n_calls}"
        f"（超时/异常={n_to}）  可约闭合={n_red}\n"
        f"  逃逸势总量 ΣE={tot}  密度={tot / max(n_calls, 1):.4f}"
    )


def path_short(p):
    return re.sub(r".*/", "", p)


if __name__ == "__main__":
    main()
