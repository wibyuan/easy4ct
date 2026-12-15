# 复验放电树

## 首次准备

需要 Linux 或 WSL、C 编译器、Make、Python 3、`flock`、`timeout` 和 `sha256sum`。本次使用 Rocq 9.2、MathComp 2.6.0 和 [fourcolor 的固定版本](https://github.com/rocq-community/fourcolor/tree/c1d6b1cd5288bea4b067aac13cdde3c18dffe018)。在能运行 `rocq`、已安装 MathComp 的环境中准备公共证明库。下列命令在独立目录里编译，保留仓库的子模块版本。

```sh
export FOURCOLOR_DIR="${XDG_CACHE_HOME:-$HOME/.cache}/easy4ct-rocq/fourcolor"
git clone https://github.com/rocq-community/fourcolor.git "$FOURCOLOR_DIR"
git -C "$FOURCOLOR_DIR" checkout --detach c1d6b1cd5288bea4b067aac13cdde3c18dffe018
(
    cd "$FOURCOLOR_DIR" || exit 1
    rocq makefile -f _CoqProject -o Makefile.rocq
    make -f Makefile.rocq -j4 theories/proof/present.vo
)
```

完整证明还需要五度、六度、可约性和拓扑部分。这些模块只需准备一次。

```sh
make -C "$FOURCOLOR_DIR" -f Makefile.rocq -j4 \
    theories/proof/present5.vo theories/proof/present6.vo \
    theories/proof/reducibility.vo theories/proof/cube.vo \
    theories/proof/discretize.vo theories/proof/finitize.vo
```

已有构建可以直接设置 `FOURCOLOR_DIR` 指向含 `theories/` 的目录。用 `ROCQ` 指定编译器可执行文件的完整路径。默认先查找仓库中已构建的 `fourcolor/`，再查找上述缓存目录。

## 检查五份证书

在仓库根目录运行。第一条命令检查仓库收录的 GIN 证书，第二条以相同转换器和编译器复验 RSST 原树。

```sh
sh cert-generator/check-records.sh --full
sh cert-generator/check-records.sh --full rsst/code
```

每次运行会在 `cert-generator/out/check.*/` 新建独立目录。每份文件都要通过 `verify_rv` 和 RSST 原版 `discharge`，再将其逐条译成 Rocq 代码，由 `rocq compile` 证明 `excludeN : excluded_arity N`。日志记录三项退出码和输入 SHA-256。生成脚本和证明对象分别位于 `rocq/presentN.v` 和 `rocq/presentN.vo`。去掉 `--full` 时仅逐份执行三验收。

使用默认目录时，脚本还会将生成的源码和仓库 [rocq/](../rocq/) 中的文件逐字节比较。`--full` 在隔离目录里使用本次生成的五个模块，重新编译 `unavoidability.v`、`combinatorial4ct.v` 和 `fourcolor.v`。加载目录排除了原库的五个同名模块及下游编译产物。脚本要求三个定理的 `Print Assumptions` 均返回 `Closed under the global context`，结果记录在 `fourcolor.log` 中。

## 只用实际命中的构型

用上面第一次运行输出的 `Verification logs` 路径替换下面的示例目录。该命令用 RSST 的详细输出模式重放五棵树，按度数收集 `H` 和 `R` 中的成功匹配。对每个 `Conf(i,j,k)`，使用从零开始的下标 `70*(i-1) + 7*(j-1) + k-1` 从 `the_configs` 取出构型。[编号出处](../rsst/code/discharge.c#L879)

```sh
run=cert-generator/out/check.XXXXXX
python3 -B cert-generator/check_rocq.py --link --matched "$run"
wc -lc "$run"/matched/present*.v
wc -c "$run"/matched/present*.vo
```

Rocq 从原库的 `reducibility` 推出各子集可约，随后仅用各自的子集检查毂盖和可约性。命令重新编译五个模块及其下游证明，结果写入本次运行的 `matched/`。模板根据 fourcolor 的 `present.v` 改写，沿用 CeCILL-B 许可。[实验结果](../README.md#换进-rocq-证明后脚本缩短了多少) · [模板](matched/present.v.in) · [上游源码](https://github.com/rocq-community/fourcolor/blob/c1d6b1cd5288bea4b067aac13cdde3c18dffe018/theories/proof/present.v) · [许可](matched/LICENSE)

## 单份核验和转换

上面的批量命令会编译两套 C 程序。单份核验的日志和 Rocq 输出写在候选文件旁边。也可以单独运行转换器生成源码。

```sh
sh cert-generator/verify.sh /path/to/present11
python3 cert-generator/present_to_rocq.py /path/to/present11 /path/to/present11.v
```

`C/H/R/S` 分别转为 `Pcase/Hubcap/Reducible/Similar`。RSST 的第 i 个帽点对应下一扇区的 `h`。对称指令给出的是登记行号，转换器将它还原成已证明的分裂分支。每条指令在源码中占一行，常规转换每份另有七行固定内容。比较时两组都经过同一转换器，字节数用 `wc -c` 统计。脚本行数和编译对象大小都只统计这五个模块。`.vo` 大小可能随编译器和库版本变化。

[检查脚本](check-records.sh) · [单份验收](verify.sh) · [转换器](present_to_rocq.py) · [证明编译与组合](check_rocq.py) · [证书清单](GIN-found/MANIFEST.md)
