#!/bin/sh
# verify.sh —— 逐份核对两套 C 验证器和 Rocq 证明
#
# 用法: verify.sh <候选文件> [timeout秒]
#
# C 验证器从工作目录读取 rules 和 unavoidable.conf。直接记录各自退出码。
set -u
F=${1:?用法: verify.sh <候选文件> [timeout秒]}
T=${2:-300}
ROOT=$(realpath -- "$(dirname -- "$0")/..") || exit 9
CODE=$(realpath -- "${GEN_INPUT_DIR:-$ROOT/rsst/code}") || exit 9

case "$F" in /*) ;; *) F="$(pwd)/$F" ;; esac
[ -f "$F" ] || { echo "无此文件: $F" >&2; exit 9; }
D=$(dirname "$F")
B=$(basename "$F")

cd "$CODE" || exit 9
exec 9>".gen.lock"
flock -n 9 || { echo "验证目录正在使用: $CODE" >&2; exit 8; }

BEFORE=$(sha256sum < "$F") || exit 9
timeout "$T" "$ROOT/cert-verifier/verify_rv" "$F" > "$D/$B.rv.log" 2>&1
RC1=$?
timeout "$T" "$ROOT/rsst/code/discharge" "$F" > "$D/$B.orig.log" 2>&1
RC2=$?

RV_LAST=$(tail -n 1 "$D/$B.rv.log")
ORIG_LAST=$(tail -n 1 "$D/$B.orig.log")
echo "rv : $RV_LAST"
echo "org: $ORIG_LAST"
RC3=skipped
if [ "$RC1" = 0 ] && [ "$RC2" = 0 ] &&
   [ "$RV_LAST" = "$F verified." ] && [ "$ORIG_LAST" = "$F verified." ]; then
    timeout "$T" python3 -B "$ROOT/cert-generator/check_rocq.py" "$F" > "$D/$B.rocq.log" 2>&1
    RC3=$?
    cat "$D/$B.rocq.log"
fi
echo "rv-exit=$RC1 original-exit=$RC2 rocq-exit=$RC3"
AFTER=$(sha256sum < "$F") || exit 9
if [ "$RC3" = 0 ] && [ "$BEFORE" = "$AFTER" ]; then
    echo "VERDICT: PASS（三验收）"
    exit 0
fi
echo "VERDICT: FAIL（日志目录 $D）"
exit 1
