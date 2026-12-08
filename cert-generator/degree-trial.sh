#!/bin/sh
# One fresh, reproducible wheel search. Only rules and configurations are
# copied into the working directory read by the generator and both checkers.
set -eu
mode=${1:?expected plain or edge}
family=${2:?expected pairs or cycles}
d=${3:?expected hub degree}
seconds=${4:-7200}
level=${5:-}
case "$mode" in plain|edge) ;; *) exit 2 ;; esac
case "$family" in pairs|cycles) ;; *) exit 2 ;; esac
case "$d" in 7|8|9|10|11) ;; *) exit 2 ;; esac
case "$level" in ''|9|10|11) ;; *) exit 2 ;; esac
root=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
out=$(mktemp -d "$root/cert-generator/out-trial-$d-$mode-$family${level:+-L$level}.XXXXXX")
inputs="$out/inputs"
mkdir "$inputs"
cp "$root/rsst/code/rules" "$root/rsst/code/unavoidable.conf" "$inputs/"
(cd "$inputs" && sha256sum rules unavoidable.conf) > "$out/inputs.sha256"
git -C "$root" rev-parse HEAD > "$out/revision.txt"
printf '%s\n' "$out"
set -- "GEN_PEEL=$mode" "GEN_INPUT_DIR=$inputs"
if [ -n "$level" ]; then set -- "$@" "GEN_ABL=depth$level"; fi
if [ "$family" = cycles ]; then set -- "$@" GEN_CYCLE_COVER=1; fi
start=$(date +%s)
rc=0
env -i PATH=/usr/bin:/bin LANG=C.UTF-8 "$@" /bin/sh "$root/cert-generator/run.sh" \
    "$d" "$seconds" "$out" > "$out/search.log" 2>&1 || rc=$?
end=$(date +%s)
actual_level=$(sed -n 's/^max_leaf_level=//p' "$out/search.log")
printf 'degree=%s\nselection=%s\ncover=%s\nmax_leaf_level=%s\nsearch_exit=%s\nsearch_seconds=%s\n' \
    "$d" "$mode" "$family" "${actual_level:-unknown}" "$rc" "$((end - start))" > "$out/result.txt"
if [ "$rc" -ne 0 ]; then cat "$out/result.txt"; exit "$rc"; fi
grep -q "^FOUND d=$d " "$out/search.log" || exit 1
set -- "$out"/pgen-"$d".*
[ "$#" = 1 ] && [ -f "$1" ] || exit 2
candidate=$1
GEN_INPUT_DIR="$inputs" /bin/sh "$root/cert-generator/verify.sh" "$candidate" 300 \
    > "$out/acceptance.txt" 2>&1
(cd "$inputs" && sha256sum -c ../inputs.sha256) > "$out/input-check.txt"
wc -l < "$candidate" | awk '{print "lines=" $1}' >> "$out/result.txt"
sha256sum "$candidate" | awk '{print "sha256=" $1}' >> "$out/result.txt"
grep '^\[stats\]' "$out/search.log" >> "$out/result.txt"
cat "$out/result.txt" "$out/acceptance.txt"
