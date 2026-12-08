"""Reprice real C and H states with the verifier's pair bounds."""

import argparse
from collections import Counter
from functools import lru_cache
import json
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
AX = runpy.run_path(str(HERE / "replay-axis.py"))
TRIPLE = re.compile(r"\((\d+),(\d+),(-?\d+)\)")


def minimum_costs(matrix):
    d = len(matrix)
    full = (1 << d) - 1
    cost = [[min(matrix[i][j], matrix[j][i]) if i != j else 2 * matrix[i][i]
             for j in range(d)] for i in range(d)]

    @lru_cache(None)
    def pairs(mask):
        if not mask:
            return 0
        first = mask & -mask
        i = first.bit_length() - 1
        rest = mask ^ first
        options = [cost[i][i] + pairs(rest)]
        for j in range(i + 1, d):
            if rest & (1 << j):
                options.append(2 * cost[i][j] + pairs(rest ^ (1 << j)))
        return min(options)

    @lru_cache(None)
    def assignment(mask):
        if not mask:
            return 0
        row = d - mask.bit_count()
        return min(cost[row][j] + assignment(mask ^ (1 << j))
                   for j in range(d) if mask & (1 << j))

    return pairs(full), assignment(full)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("presentation", type=Path)
    parser.add_argument("--c-stride", type=int, default=0,
                        help="also price every nth internal C, starting at the root")
    args = parser.parse_args()
    if args.c_stride < 0:
        parser.error("c-stride must be nonnegative")
    d, rows = AX["parse"](args.presentation)
    folder = Path(tempfile.mkdtemp(dir=HERE, prefix=f"out-cover-replay-{d}-"))
    inputs = folder / "inputs"
    inputs.mkdir()
    for name in ("rules", "unavoidable.conf"):
        shutil.copyfile(ROOT / "rsst/code" / name, inputs / name)
    axes = {0: AX["init_axle"](d)}
    pairs_file = folder / "pairs"
    pairs_file.write_text("".join(f"{i+1} {j+1}\n" for i in range(d) for j in range(d)))
    axle_file = folder / "wheel"
    budget = 20 * (d - 6) + 1
    n_c = 0
    counts = Counter()
    witness = None
    with (folder / "states.jsonl").open("w") as out:
        for line, (level, kind, rest) in enumerate(rows, 2):
            if kind not in ("C", "H"):
                continue
            axis = axes[level]
            triples = []
            if kind == "C":
                n, m = map(int, rest.split()[:2])
                axes[level], axes[level + 1] = AX["step"](axis, d, n, m)
                test = args.c_stride and n_c % args.c_stride == 0
                n_c += 1
                if not test:
                    continue
            else:
                triples = [tuple(map(int, values)) for values in TRIPLE.findall(rest)]
                incidence = Counter(k for i, j, _ in triples if i != j for k in (i, j))
                if 2 not in incidence.values():
                    continue
            with axle_file.open("w") as axle_out:
                print("D", d, file=axle_out)
                for i, (lo, up) in enumerate(axis, 1):
                    if lo > 5 or up < 12:
                        print("P", i, lo, min(up, 12), file=axle_out)
            run = subprocess.run(
                [ROOT / "cert-verifier/verify_rv", "--ldbatch", axle_file, pairs_file],
                cwd=inputs, capture_output=True, text=True, check=True, timeout=300,
            )
            values = list(map(int, re.findall(r"^RV_LD (-?\d+)$", run.stdout, re.M)))
            if len(values) != d * d or min(values) < 0:
                raise RuntimeError(f"incomplete matrix at line {line}")
            matrix = [values[i*d:(i+1)*d] for i in range(d)]
            paired, cyclic = minimum_costs(matrix)
            if cyclic > paired:
                raise AssertionError((line, paired, cyclic))
            if kind == "H" and cyclic > budget:
                raise AssertionError(f"cycle leaf cannot be recovered at line {line}")
            counts[f"{kind}_priced"] += 1
            strict = cyclic <= budget < paired
            counts[f"{kind}_newly_closable"] += int(strict)
            data = dict(line=line, level=level, kind=kind, pairs=paired,
                        cycles=cyclic, budget=budget, emitted=triples, matrix=matrix)
            if strict and witness is None:
                witness = {k: v for k, v in data.items() if k != "matrix"}
            out.write(json.dumps(data) + "\n")
    summary = dict(degree=d, source=str(args.presentation), c_stride=args.c_stride,
                   C_in_source=n_c, counts=counts, first_witness=witness)
    (folder / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(folder)
    print(json.dumps(summary, sort_keys=True))


if __name__ == "__main__":
    main()
