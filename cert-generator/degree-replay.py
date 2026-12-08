"""Paired replay of fresh first choices on the project's historical C states."""

import argparse
from collections import Counter
import hashlib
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


def wheel_edges(d):
    for i in range(1, d + 1):
        prev = (i - 2) % d + 1
        yield 0, i
        yield i, prev
        yield i, d + prev
        yield i, d + i


def indexed(axis, d):
    upper = [d] + [bounds[1] for bounds in axis]
    return sum((i == 0 or upper[i] <= 8) and upper[j] <= 8
               for i, j in wheel_edges(d))


def choices(axis, d):
    allowed = AX["valid_candidates"](axis, d)
    # At the first choice on this axle the lowest eligible upper cut
    # fixes a degree on its nested side. Remaining positions break ties.
    k = min(-m for _, m in allowed if m < 0)
    positions = sorted(n for n, m in allowed if m == -k)
    children = {n: AX["step"](axis, d, n, -k)[1] for n in positions}
    plain = positions[0]
    edge = max(positions, key=lambda n: indexed(children[n], d))
    return k, plain, edge, children


def rv_red(axis, d, inputs, axis_file):
    with axis_file.open("w") as out:
        print("D", d, file=out)
        for n, (lo, up) in enumerate(axis, 1):
            if lo != 5 or up < 12:
                print("P", n, lo, min(12, up), file=out)
    result = subprocess.run(
        [ROOT / "cert-verifier/verify_rv", "--reducible", axis_file],
        cwd=inputs, text=True, capture_output=True, timeout=30,
    )
    match = re.search(r"^RV_RED ([01])$", result.stdout, re.MULTILINE)
    if result.returncode or not match:
        raise RuntimeError(f"R query failed ({result.returncode}): {result.stderr}")
    return int(match[1])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("presentation", type=Path)
    parser.add_argument("--stride", type=int, default=1)
    args = parser.parse_args()
    if args.stride < 1:
        parser.error("stride must be positive")
    present = args.presentation.resolve(strict=True)
    d, lines = AX["parse"](present)
    folder = Path(tempfile.mkdtemp(dir=HERE, prefix=f"out-degree-replay-{d}-"))
    inputs = folder / "inputs"
    inputs.mkdir()
    for name in ("rules", "unavoidable.conf"):
        shutil.copyfile(ROOT / "rsst/code" / name, inputs / name)
    axes = {0: AX["init_axle"](d)}
    counts = Counter()
    queries = {}
    axis_file = folder / "query.axle"
    with (folder / "states.jsonl").open("w") as out:
        for number, (level, kind, rest) in enumerate(lines, 2):
            if kind != "C":
                continue
            axis = axes[level]
            n, m = map(int, rest.split()[:2])
            axes[level], axes[level + 1] = AX["step"](axis, d, n, m)
            counts["C"] += 1
            if (counts["C"] - 1) % args.stride:
                continue
            counts["sampled"] += 1
            k, plain, edge, children = choices(axis, d)
            counts["different_choices"] += int(plain != edge)
            verdicts = []
            for pos in (plain, edge):
                key = tuple(children[pos])
                if key not in queries:
                    queries[key] = rv_red(key, d, inputs, axis_file)
                verdicts.append(queries[key])
            counts["plain_R"] += verdicts[0]
            counts["edge_R"] += verdicts[1]
            counts["plain_only"] += verdicts == [1, 0]
            counts["edge_only"] += verdicts == [0, 1]
            json.dump(dict(line=number, depth=level, k=k, plain=plain, edge=edge,
                           indexed_before=indexed(axis, d),
                           indexed_after=[indexed(children[p], d) for p in (plain, edge)],
                           reducible=verdicts), out)
            out.write("\n")
    report = dict(degree=d, file=present.name, stride=args.stride,
                  sha256=hashlib.sha256(present.read_bytes()).hexdigest(),
                  queries=len(queries), counts=counts)
    (folder / "summary.json").write_text(json.dumps(report, indent=2) + "\n")
    print(folder)
    print(json.dumps(report, sort_keys=True))


if __name__ == "__main__":
    main()
