#!/bin/sh
# run.sh —— 生成器唯一标准启动入口（杜绝 cwd/相对路径事故的复发）
#
# 用法: run.sh <d> [timeout秒] [canddir]
#   env 透传: GEN_EXT=1(扩展条件枚举) GEN_DBG=1 GEN_TRACE=1 GEN_ABL=...
#
# 封装五条铁律（机械化，不依赖操作者记忆）：
#   0. 运行前强制重建——杜绝"改码后忘编译跑旧二进制"；
#   1. 一切外部可执行路径绝对化（禁令 8）；
#   2. 验证器/生成器的子进程必须从 rsst/code 读 rules/unavoidable.conf
#      ——本脚本强制 cd 到该目录（历史上三次因 cwd 错误产生无效运行）；
#   3. 一切运行必须带 timeout 保护；
#   4. flock 单实例锁——并发实例会互踩共享文件
#      （outlet.et / rules 读侧虽只读，但 verify_rv 每次运行都重写 outlet.et，
#      并发即撕写；本会话后台主跑与前台实验互踩致双亡、实验结论作废）。
#      锁文件在 CODE 下，故同 cwd 的所有实例天然串行。
set -eu
D=${1:?用法: run.sh <d> [timeout秒] [canddir]}
T=${2:-600}
ROOT=$(git -C "$(dirname -- "$0")" rev-parse --show-toplevel) || exit 9
CODE=$(realpath -- "${GEN_INPUT_DIR:-$ROOT/rsst/code}")
OUT=${3:-$ROOT/cert-generator/out}

for f in "$ROOT/cert-generator/gen" "$ROOT/cert-verifier/verify_rv" "$ROOT/rsst/code/discharge"; do
    case "$f" in /*) ;; *) echo "非绝对路径: $f" >&2; exit 9;; esac
done
[ -d "$CODE" ] || { echo "缺少 $CODE" >&2; exit 9; }
mkdir -p "$OUT"
OUT=$(realpath -- "$OUT")

# 铁律 0：重建（失败即中止，绝不跑旧二进制）
# 铁律 5：脏源拒绝——gen.c 相对 HEAD 有未提交修改即拒跑。规则 5（细粒度
# commit）的机械执行：edit→build→commit 三绑定，不提交就跑不了。
# 确需带脏改动运行的罕见场合，GEN_DIRTY=1 显式豁免（豁免本身留痕于日志）。
if [ -z "${GEN_DIRTY:-}" ]; then
    if ! git -C "$ROOT" diff --quiet -- cert-generator/gen.c; then
        echo "cert-generator/gen.c 存在未提交修改——按规则5先提交再运行（豁免：GEN_DIRTY=1）" >&2
        exit 7
    fi
else
    echo "警告：GEN_DIRTY=1 豁免脏源检查，本次运行基于未提交代码" >&2
fi
make -C "$ROOT/cert-generator" gen >&2

# 铁律 4：单实例锁（fd 9 经 exec timeout 存续整个运行期）
LOCK="$CODE/.gen.lock"
exec 9>"$LOCK"
flock -n 9 || { echo "并发禁止：另一实例持有 $LOCK" >&2; exit 8; }

cd "$CODE"
exec timeout "${T}" "$ROOT/cert-generator/gen" "$D" \
    "$ROOT/cert-verifier/verify_rv" \
    "$ROOT/rsst/code/discharge" \
    "$OUT"
