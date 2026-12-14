#!/bin/sh
# From a Git checkout, verify the published trees against the bundled RSST inputs.
set -eu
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
    cp "cert-generator/GIN-found/$file" "$run/$file"
    sh cert-generator/verify.sh "$run/$file"
done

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
