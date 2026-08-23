#!/usr/bin/env python3
# 结构审计：present7-11 —— 提炼可参照模式（临时脚本，不入库）
import re
from collections import Counter
from pathlib import Path

base = Path('/home/wibyu/easy4ct/rsst/code')

for d in range(7, 12):
    f = base / f'present{d}'
    lines = f.read_text().splitlines()
    cmd = Counter()
    depth = Counter()
    cond_n = Counter()
    cond_m = Counter()
    hubcaps = []          # (n_elem, v_min, pairs_of_repeated_xy, neg_v_count)
    sym = []
    maxdepth = 0
    for ln in lines:
        m = re.match(r'^\s*L(\d+)\s+(\S)', ln)
        if not m:
            continue
        lv = int(m.group(1)); kind = m.group(2)
        maxdepth = max(maxdepth, lv)
        depth[lv] += 1
        cmd[kind] += 1
        rest = ln.split(None, 2)[2] if len(ln.split(None, 2)) > 2 else ''
        if kind == 'C':
            nm = re.match(r'(\d+)\s+(-?\d+)', rest)
            if nm:
                cond_n[int(nm.group(1))] += 1
                cond_m[int(nm.group(2))] += 1
        elif kind == 'H':
            triples = re.findall(r'\((\d+),(\d+),(-?\d+)\)', rest)
            hubcaps.append(len(triples))
        elif kind == 'S':
            sym.append(rest.strip())
    # 毂盖聚合
    hc_dist = Counter(hubcaps)
    print(f'===== present{d}: {len(lines)} lines, maxdepth={maxdepth}')
    print(f'  instr: C={cmd.get("C",0)} R={cmd.get("R",0)} H={cmd.get("H",0)} S={cmd.get("S",0)} (H 行即毂盖)')
    print(f'  depth distribution: {dict(sorted(depth.items()))}')
    print(f'  condition n in [1..5d]: n<=d: {sum(v for k,v in cond_n.items() if k<=d)}, (d,2d]: {sum(v for k,v in cond_n.items() if d<k<=2*d)}, >2d: {sum(v for k,v in cond_n.items() if k>2*d)}')
    print(f'  condition m values: {dict(sorted(cond_m.items()))}')
    print(f'  hubcap elems per H line: {dict(sorted(hc_dist.items()))}')
    print(f'  symmetry lines sample: {sym[:3]}  (total {len(sym)})')
