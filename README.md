# easy4ct · 四色定理放电树压缩

同一组放电规则，同一批可约构型，证明需要分多少次情况？

我们固定 Robertson、Sanders、Seymour 和 Thomas（RSST）的 32 条放电规则与 633 个构型，重新搜索了中心度数 7–11 的五棵放电树。**显式节点从 13,735 个降到 3,661 个，减少 73.35%。** 五份新证书均通过原版 `discharge` 和项目复核器 `verify_rv`。

[证书与哈希](cert-generator/GIN-found/MANIFEST.md) · [搜索与训练记录](DEVLOG.md) · [前人做过哪些压缩](research/related-work.md) · [复验](#复验)

![十一度放电树，左侧 RSST 原版有 341 个节点，右侧新树有 57 个节点，两图采用相同比例](research/present11.png)

> **注意**　实际上，`H` 节点也需要对构型进行可约性检查，因此本图**没有**去除 `present11` 对可约构型集的调用。右图中的 `present11` 的 16 个 `H` 节点均触发了这项检查，合计用到 14 种构型。[原版验证器中的检查](rsst/code/discharge.c#L642-L646)

以十一度为例。原树先问第一个邻点的度数是否至少为 8，新树先问它是否恰为 5。两棵树都覆盖全部情形，分别用到 170 和 28 次二分。图中每个点对应一条证明指令，树高按根到叶的最长路径边数计算。[原树开头](rsst/code/present11#L1-L12) · [新树开头](cert-generator/GIN-found/present11#L1-L12)

## 五份完整证书

| 中心度数 | RSST 行数 | 当前行数 | RSST 节点 | 当前节点 | 节点减少 |
|---:|---:|---:|---:|---:|---:|
| 11 | [343](rsst/code/present11) | [59](cert-generator/GIN-found/present11) | 341 | 57 | 83.28% |
| 10 | [867](rsst/code/present10) | [257](cert-generator/GIN-found/present10) | 865 | 255 | 70.52% |
| 9 | [2,809](rsst/code/present9) | [845](cert-generator/GIN-found/present9) | 2,807 | 843 | 69.97% |
| 8 | [4,425](rsst/code/present8) | [1,361](cert-generator/GIN-found/present8) | 4,423 | 1,359 | 69.27% |
| 7 | [5,301](rsst/code/present7) | [1,149](cert-generator/GIN-found/present7) | 5,299 | 1,147 | 78.35% |
| **合计** | **13,745** | **3,671** | **13,735** | **3,661** | **73.35%** |

本次调优以缩短放电树为目标，复验时还发现，五棵树实际用到的可约构型从 RSST 原证书的 **629 种** 降到了 **628 种**。[构型统计](DEVLOG.md#实际用到的可约构型)

文件行数含首行 `Degree` 和末行 `Q.E.D.`。其余每一行对应一个节点。分裂指令 `C` 创建两个子情形。其余三类指令分别以毂盖给出电荷上界（`H`）、检查可约性（`R`）或复用对称情形（`S`），从而结束一个分支。[指令定义与原程序](rsst/code/discharge.c#L241-L281)

## 这些树是怎样找到的

确定性生成器先构造了五份能通过核验的证明。随后，图神经网络 GIN 从自身搜索中学习哪些分裂更有希望。搜索器用两侧实际得到的子树长度比较候选，还能把不同轮次发现的分支重组成更短的整树。[确定性证书](cert-generator/found/MANIFEST.md) · [生成器源码](cert-generator/gen.c)

一次从空树开始的实验中，首轮得到 4,293 行，继续探索后降到 4,159 行，只汇总该次搜索发现的分支就能重组到 3,837 行。表中的 **3,671 行** 汇集了多次实验的成果。能否把这些经验学回模型，让它从空树稳定生成同样短的证书，仍是开放问题。[实验对照](DEVLOG.md)

前人也研究过选择分支、合并放电情形和重建局部证明。我们逐路径比较了两套公开证书，发现构型数量减少时，放电树仍可能变长。[文献调研与逐树复算](research/related-work.md)

## 复验

在装有 C 编译器、Make 和 `flock` 的 Linux 或 WSL 环境中，从仓库根目录运行以下命令。

```sh
sh cert-generator/check-records.sh
```

脚本编译两个核验程序，逐份打印 `VERDICT: PASS`，再输出两组行数和节点数。证书可以直接用 CPU 检查，日志保存在 `cert-generator/out/`。[检查脚本](cert-generator/check-records.sh) · [复核器源码](cert-verifier/rv_discharge.c) · [单份核验](cert-generator/WORKFLOW.md)

## 证明与来源

RSST 的原程序和数据附有学术研究用途许可。这里统计的是不可避免性证明中这五棵树的显式指令数。每条叶指令内部的验证工作量各有差异，验证时间需要另行测量。[原论文](https://doi.org/10.1006/jctb.1997.1750) · [放电说明](https://arxiv.org/abs/1401.6485) · [代码来源与许可](rsst/README.md) · [规则](rsst/code/rules) · [构型](rsst/code/unavoidable.conf)
