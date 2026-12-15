#!/bin/sh
# From a Git checkout, verify the published trees against the bundled RSST inputs.
set -eu
if [ "${1:-}" = "--full" ]; then
    full=yes
    shift
else
    full=no
fi
if [ "$#" -gt 1 ]; then
    echo "Usage: sh check-records.sh [--full] [certificate directory]" >&2
    exit 2
fi
if [ "$#" = 1 ]; then
    source_dir=$(realpath -- "$1")
else
    source_dir=cert-generator/GIN-found
fi
cd "$(dirname "$0")/.."
export GEN_INPUT_DIR="$PWD/rsst/code"
cc -std=gnu89 -O2 rsst/code/discharge.c -o rsst/code/discharge
make -C cert-verifier

# verify.sh writes its logs next to the candidate. Keep the published files clean.
mkdir -p cert-generator/out
run=$(mktemp -d cert-generator/out/check.XXXXXX)
echo "Verification logs: $run"
for degree in 11 10 9 8 7; do
    file="present$degree"
    cp "$source_dir/$file" "$run/$file"
    if ! sh cert-generator/verify.sh "$run/$file" > "$run/$file.acceptance.txt" 2>&1; then
        cat "$run/$file.acceptance.txt" >&2
        exit 1
    fi
    cat "$run/$file.acceptance.txt"
    if [ "$#" = 0 ]; then
        cmp "rocq/$file.v" "$run/rocq/$file.v"
    fi
done

if [ "$full" = yes ]; then
    if ! python3 -B cert-generator/check_rocq.py --link "$run" > "$run/fourcolor.log" 2>&1; then
        cat "$run/fourcolor.log" >&2
        exit 1
    fi
    cat "$run/fourcolor.log"
fi
wc -lc "$run"/rocq/present*.v
wc -c "$run"/rocq/present*.vo

for folder in rsst/code "$run"; do
    echo "$folder"
    awk '
        FNR == 1 { degree = $2 }
        /^ *L[0-9]+[[:space:]]/ { nodes++ }
        /^Q\.E\.D\.$/ {
            printf "d%2d   %5d lines   %5d nodes\n", degree, FNR, nodes
            total += nodes
            nodes = 0
        }
        END { printf "total %5d lines   %5d nodes\n", NR, total }
    ' "$folder/present11" "$folder/present10" "$folder/present9" \
      "$folder/present8" "$folder/present7"
done
