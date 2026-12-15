#!/usr/bin/env python3
"""Translate an RSST presentation into Gonthier's fourcolor proof language."""

import argparse
import re
from pathlib import Path


MEMBER = re.compile(r"\((\d+),(\d+),(-?\d+)\)")
LOCATIONS = ("s", "h", "f1", "f2", "f3")


def hubcap(args):
    if not args:
        raise ValueError("empty hubcap")
    members = []
    for token in args:
        match = MEMBER.fullmatch(token)
        if not match:
            raise ValueError(f"invalid hubcap member {token}")
        i, j, bound = map(int, match.groups())
        indices = str(i) if i == j else f"{i},{j}"
        limit = str(bound) if bound >= 0 else f"({bound})"
        members.append(f"$[{indices}]<={limit}")
    return "Hubcap " + " ".join(members) + " $."


def translate(text):
    lines = text.splitlines()
    if len(lines) < 3 or lines[-1].strip() != "Q.E.D.":
        raise ValueError("incomplete presentation")
    header = re.fullmatch(r"Degree\s+(7|8|9|10|11)", lines[0].strip())
    if not header:
        raise ValueError("expected Degree 7 through Degree 11")
    degree = int(header[1])
    # A right child can register the preceding left proof. RSST identifies
    # the registration line, while Similar refers to the split that proved it.
    pending = [(0, None)]
    registered = {}
    referenced = set()
    commands = []
    for line, row in enumerate(lines[1:-1], 2):
        fields = row.split()
        if not pending or len(fields) < 2:
            raise ValueError(f"unexpected instruction at line {line}")
        level, previous = pending.pop()
        tag, op, *args = fields
        if tag != f"L{level}":
            raise ValueError(f"expected L{level} at line {line}")
        if op == "C":
            position, mark = map(int, args)
            role, sector = divmod(position - 1, degree)
            if not 0 <= role < len(LOCATIONS) or not (-8 <= mark <= -5 or 6 <= mark <= 9):
                raise ValueError(f"invalid split at line {line}")
            if previous is not None:
                registered[line] = (level, previous)
            pending.extend([(level, line), (level + 1, None)])
            test = f"> {mark - 1}" if mark > 0 else f"<= {-mark}"
            # The cap between spokes i and i+1 belongs to subpart i+1 in Rocq.
            if role == 1:
                sector = (sector + 1) % degree
            cmd = f"Pcase: {LOCATIONS[role]}[{sector + 1}] {test}."
        elif op == "S":
            turns, reflected, depth, source = map(int, args)
            if source not in registered or registered[source][0] != depth:
                raise ValueError(f"unknown symmetry at line {line}")
            if reflected not in (0, 1) or not 0 <= turns <= degree:
                raise ValueError(f"invalid symmetry at line {line}")
            split = registered[source][1]
            referenced.add(split)
            mirror = "*" if reflected else ""
            cmd = f"Similar to {mirror}L{split}[{turns}]."
        elif op == "R" and not args:
            cmd = "Reducible."
        elif op == "H":
            cmd = hubcap(args)
        else:
            raise ValueError(f"invalid instruction at line {line}")
        commands.append((level, cmd))
    if pending:
        raise ValueError("missing branch before Q.E.D.")

    script = [
        "From mathcomp Require Import ssreflect ssrfun ssrbool ssrnat ssrint.",
        "From fourcolor Require Import part hubcap present.",
        "",
        f"Lemma exclude{degree} : excluded_arity {degree}.",
        "Proof.",
        "Presentation red.",
    ]
    for line, (level, cmd) in enumerate(commands, 2):
        if line in referenced:
            cmd = cmd.replace("Pcase:", f"Pcase L{line}:")
        script.append("  " * level + cmd)
    return degree, "\n".join([*script, "Qed.", ""])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("presentation", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.output.suffix != ".v" or args.output.resolve() == args.presentation.resolve():
        parser.error("choose a separate .v output file")
    try:
        _, script = translate(args.presentation.read_text(encoding="ascii"))
    except ValueError as exc:
        parser.error(str(exc))
    args.output.write_text(script, encoding="ascii")


if __name__ == "__main__":
    main()
