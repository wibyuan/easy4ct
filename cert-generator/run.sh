#!/bin/sh
# run.sh —— 生成器唯一标准启动入口（杜绝 cwd/相对路径事故的复发）
#
# 用法: run.sh <d> [timeout秒] [canddir]
#   env 透传: GEN_EXT=1(扩展条件枚举) GEN_DBG=1 GEN_TRACE=1 GEN_ABL=...
#
# 封装三条铁律：
#   1. 一切外部可执行路径绝对化（禁令 8）；
#   2. 验证器/生成器的子进程必须从 rsst/code 读 rules/unavoidable.conf
#      ——本脚本强制 cd 到该目录（历史上三次因 cwd 错误产生无效运行）；
#   3. 一切运行必须带 timeout 保护。
set -eu
D=${1:?用法: run.sh <d> [timeout秒] [canddir]}
T=${2:-600}
ROOT=/home/wibyu/easy4ct
CODE="$ROOT/rsst/code"
OUT=${3:-$ROOT/cert-generator/out}

for f in "$ROOT/cert-generator/gen" "$ROOT/cert-verifier/verify_rv" "$ROOT/rsst/code/discharge"; do
    case "$f" in /*) ;; *) echo "非绝对路径: $f" >&2; exit 9;; esac
done
[ -d "$CODE" ] || { echo "缺少 $CODE" >&2; exit 9; }
mkdir -p "$OUT"

cd "$CODE"
exec timeout "${T}" "$ROOT/cert-generator/gen" "$D" \
    "$ROOT/cert-verifier/verify_rv" \
    "$ROOT/rsst/code/discharge" \
    "$OUT"
