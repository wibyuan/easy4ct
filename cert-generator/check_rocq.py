#!/usr/bin/env python3
"""Compile a presentation, or link five freshly checked presentations into fourcolor."""

import argparse
import hashlib
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

from present_to_rocq import translate


ROOT = Path(__file__).resolve().parents[1]
CACHE = Path(os.getenv("XDG_CACHE_HOME", Path.home() / ".cache")) / "easy4ct-rocq"
DEFAULT = ROOT / "fourcolor"
if not (DEFAULT / "theories/proof/present.vo").is_file():
    DEFAULT = CACHE / "fourcolor"
LIBRARY = Path(os.getenv("FOURCOLOR_DIR", DEFAULT)).resolve() / "theories"
ROCQ = os.getenv("ROCQ") or shutil.which("rocq") or str(CACHE / "bin/rocq")
DEGREES = range(7, 12)
DOWNSTREAM = ("unavoidability", "combinatorial4ct", "fourcolor")


def compile_proof(work, name):
    source = work / f"{name}.v"
    cmd = [ROCQ, "compile", "-q", "-w", "-notation-overridden,-ambiguous-paths",
           "-Q", str(work), "fourcolor.proof"]
    if name in ("fourcolor", "CheckTheorems"):
        cmd.extend(["-Q", str(LIBRARY / "reals"), "fourcolor.reals"])
    result = subprocess.run([*cmd, source.name], cwd=work, check=True, stdout=subprocess.PIPE)
    sys.stdout.buffer.write(result.stdout)
    if name == "CheckTheorems" and result.stdout.splitlines().count(b"Closed under the global context") != 3:
        raise ValueError("expected three closed theorems from Print Assumptions")
    obj = source.with_suffix(".vo")
    if not obj.is_file() or not obj.stat().st_size:
        raise ValueError(f"missing proof object for {source.name}")
    print(f"{name}.v  lines={len(source.read_bytes().splitlines())} "
          f"source-bytes={source.stat().st_size} vo-bytes={obj.stat().st_size}", flush=True)


def verify(work, certificate, out):
    data = certificate.read_bytes()
    degree, script = translate(data.decode("ascii"))
    name = f"present{degree}"
    (work / f"{name}.v").write_text(script, encoding="ascii")
    compile_proof(work, name)
    if data != certificate.read_bytes():
        raise ValueError("presentation changed during compilation")
    out.mkdir(parents=True, exist_ok=True)
    for suffix in (".v", ".vo"):
        shutil.copyfile(work / (name + suffix), out / (name + suffix))
    print(f"rocq: exclude{degree} verified. sha256={hashlib.sha256(data).hexdigest()}", flush=True)


def matched_indices(certificate):
    """Read the successful Conf matches, including checks inside hubcaps."""
    code = ROOT / "rsst/code"
    indices = set()
    pattern = re.compile(rb"^Conf\((\d+),(\d+),(\d+)\):")
    # discharge writes outlet.et in its working directory. Keep the replay private.
    with TemporaryDirectory(prefix="easy4ct-matches-") as tmp:
        for name in ("rules", "unavoidable.conf"):
            shutil.copyfile(code / name, Path(tmp) / name)
        cmd = [code / "discharge", certificate, "0", "4"]
        with subprocess.Popen(cmd, cwd=tmp, stdout=subprocess.PIPE) as process:
            last = b""
            for line in process.stdout:
                last = line
                match = pattern.match(line)
                if match:
                    i, j, k = map(int, match.groups())
                    indices.add((i - 1) * 70 + (j - 1) * 7 + k - 1)
            if process.wait() or last.rstrip() != os.fsencode(certificate) + b" verified.":
                raise ValueError(f"failed to replay {certificate.name}")
    return indices


def matched_script(script, indices):
    template = Path(__file__).with_name("matched") / "present.v.in"
    header = template.read_text(encoding="ascii").rstrip()
    header = header.replace("@INDICES@", "; ".join(map(str, sorted(indices))))
    proof = script[script.index("Lemma exclude"):]
    proof = proof.replace("Hubcap ", "RestrictedHubcap ").replace("Reducible.", "RestrictedReduce.")
    return header + "\n\n" + proof


def link(work, run, matched):
    out = run / ("matched" if matched else "rocq")
    out.mkdir(exist_ok=True)
    union = set()
    for degree in DEGREES:
        name = f"present{degree}"
        actual, expected = translate((run / name).read_text(encoding="ascii"))
        if actual != degree or (run / "rocq" / f"{name}.v").read_bytes() != expected.encode("ascii"):
            raise ValueError(f"source mismatch for {name}")
        if matched:
            indices = matched_indices(run / name)
            union.update(indices)
            print(f"{name}: {len(indices)} matched configurations", flush=True)
            source = work / f"{name}.v"
            source.write_text(matched_script(expected, indices), encoding="ascii")
            compile_proof(work, name)
            shutil.copyfile(source, out / source.name)
            shutil.copyfile(work / f"{name}.vo", out / f"{name}.vo")
        else:
            shutil.copyfile(out / f"{name}.vo", work / f"{name}.vo")
    if matched:
        print(f"Distinct matched configurations: {len(union)}", flush=True)
    for name in DOWNSTREAM:
        shutil.copyfile(LIBRARY / "proof" / f"{name}.v", work / f"{name}.v")
        compile_proof(work, name)
        shutil.copyfile(work / f"{name}.vo", out / f"{name}.vo")
    (work / "CheckTheorems.v").write_text(
        "From fourcolor Require Import unavoidability combinatorial4ct fourcolor.\n"
        "Print Assumptions unavoidability.\n"
        "Print Assumptions four_color_hypermap.\n"
        "Print Assumptions four_color.\n", encoding="ascii")
    compile_proof(work, "CheckTheorems")
    print("rocq: unavoidability, four_color_hypermap, four_color verified.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path, help="certificate or a complete run directory for --link")
    parser.add_argument("--link", action="store_true")
    parser.add_argument("--matched", action="store_true",
                        help="with --link, rebuild using only configurations hit in each replay")
    parser.add_argument("--output", type=Path, help="destination for the generated .v and .vo")
    args = parser.parse_args()
    if args.matched and not args.link:
        parser.error("--matched requires --link")
    if not (LIBRARY / "proof/present.vo").is_file():
        parser.error("build fourcolor first (cert-generator/WORKFLOW.md) or set FOURCOLOR_DIR")
    path = args.path.resolve()
    replaced = {f"present{d}" for d in DEGREES} | set(DOWNSTREAM) | {"CheckTheorems"}
    with TemporaryDirectory(prefix="easy4ct-") as tmp:
        work = Path(tmp)
        # Give Rocq a single logical proof directory. No original present7..11
        # or cached downstream module can stand in for a candidate.
        for obj in (LIBRARY / "proof").glob("*.vo"):
            if obj.stem not in replaced:
                (work / obj.name).symlink_to(obj)
        if args.link:
            link(work, path, args.matched)
        else:
            verify(work, path, args.output or path.parent / "rocq")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        sys.exit(f"Rocq verification failed: {exc}")
