#!/bin/sh
# verify.sh —— 产物双验收标准入口
#
# 用法: verify.sh <候选文件> [timeout秒]
#
# 机械化的三条纪律：
#   1. 强制 cd 到 rsst/code（验证器从 cwd 读 rules/unavoidable.conf）；
#   2. 输出落日志文件、退出码直读——禁止经管道取 $?（本会话曾因
#      `discharge | tail -1; echo $?` 取到 tail 的 0 而漏看真实失败）；
#   3. 双验证器都跑：verify_rv（过程裁决）+ 原版 discharge（终审权威），
#      两行 "verified." 与两个 exit=0 同时成立才算通过。
set -u
F=${1:?用法: verify.sh <候选文件> [timeout秒]}
T=${2:-300}
ROOT=$(git -C "$(dirname -- "$0")" rev-parse --show-toplevel) || exit 9
CODE=$(realpath -- "${GEN_INPUT_DIR:-$ROOT/rsst/code}") || exit 9

case "$F" in /*) ;; *) F="$(pwd)/$F" ;; esac
[ -f "$F" ] || { echo "无此文件: $F" >&2; exit 9; }
D=$(dirname "$F")
B=$(basename "$F")

cd "$CODE" || exit 9
exec 9>".gen.lock"
flock -n 9 || { echo "验证目录正在使用: $CODE" >&2; exit 8; }

timeout "$T" "$ROOT/cert-verifier/verify_rv" "$F" > "$D/$B.rv.log" 2>&1
RC1=$?
timeout "$T" "$ROOT/rsst/code/discharge" "$F" > "$D/$B.orig.log" 2>&1
RC2=$?

echo "rv-exit=$RC1 original-exit=$RC2"
RV_LAST=$(tail -n 1 "$D/$B.rv.log")
ORIG_LAST=$(tail -n 1 "$D/$B.orig.log")
echo "rv : $RV_LAST"
echo "org: $ORIG_LAST"
if [ "$RC1" = 0 ] && [ "$RC2" = 0 ] &&
   [ "$RV_LAST" = "$F verified." ] && [ "$ORIG_LAST" = "$F verified." ]; then
    echo "VERDICT: PASS（双验收）"
    exit 0
fi
echo "VERDICT: FAIL（日志: $D/$B.rv.log / $D/$B.orig.log）"
exit 1
