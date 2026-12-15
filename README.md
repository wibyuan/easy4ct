# easy4ct · 四色定理放电树压缩

同一组放电规则，同一批可约构型，证明需要分多少次情况？

我们固定 Robertson、Sanders、Seymour 和 Thomas（RSST）的 32 条放电规则与 633 个构型，重新搜索了中心度数 7–11 的五棵放电树。**显式节点从 13,735 个降到 3,477 个，减少 74.69%。** 五份证书均通过原版 `discharge`、项目复核器 `verify_rv` 和 Rocq 验证。

[证书与哈希](cert-generator/GIN-found/MANIFEST.md) · [搜索与训练记录](DEVLOG.md) · [前人做过哪些压缩](research/related-work.md) · [复验](#复验)

![十一度放电树，左侧 RSST 原版有 341 个节点，右侧新树有 57 个节点，两图采用相同比例](research/present11.png)

> **注意**　实际上，`H` 节点也需要对构型进行可约性检查，因此本图**没有**去除 `present11` 对可约构型集的调用。右图中的 `present11` 的 16 个 `H` 节点均触发了这项检查，合计用到 14 种构型。[原版验证器中的检查](rsst/code/discharge.c#L642-L646)

以十一度为例。原树先问第一个邻点的度数是否至少为 8，新树先问它是否恰为 5。两棵树都覆盖全部情形，分别用到 170 和 28 次二分。图中每个点对应一条证明指令，树高按根到叶的最长路径边数计算。[原树开头](rsst/code/present11#L1-L12) · [新树开头](cert-generator/GIN-found/present11#L1-L12)

## 五份完整证书

| 中心度数 | RSST 行数 | 当前行数 | RSST 节点 | 当前节点 | 节点减少 |
|---:|---:|---:|---:|---:|---:|
| 11 | [343](rsst/code/present11) | [59](cert-generator/GIN-found/present11) | 341 | 57 | 83.28% |
| 10 | [867](rsst/code/present10) | [253](cert-generator/GIN-found/present10) | 865 | 251 | 70.98% |
| 9 | [2,809](rsst/code/present9) | [801](cert-generator/GIN-found/present9) | 2,807 | 799 | 71.54% |
| 8 | [4,425](rsst/code/present8) | [1,277](cert-generator/GIN-found/present8) | 4,423 | 1,275 | 71.17% |
| 7 | [5,301](rsst/code/present7) | [1,097](cert-generator/GIN-found/present7) | 5,299 | 1,095 | 79.34% |
| **合计** | **13,745** | **3,487** | **13,735** | **3,477** | **74.69%** |

本次调优以缩短放电树为目标，复验时还发现，五棵树实际用到的可约构型从 RSST 原证书的 **629 种** 降到了 **628 种**。[构型统计](DEVLOG.md#实际用到的可约构型)

文件行数含首行 `Degree` 和末行 `Q.E.D.`。其余每一行对应一个节点。分裂指令 `C` 创建两个子情形。其余三类指令分别以毂盖给出电荷上界（`H`）、检查可约性（`R`）或复用对称情形（`S`），从而结束一个分支。[指令定义与原程序](rsst/code/discharge.c#L241-L281)

## 换进 Rocq 证明后，脚本缩短了多少

同一转换器把原树和新树分别译成 Gonthier 证明里的五个 `presentN.v` 模块。每个节点对应一条证明指令，每个文件另有 7 行固定内容。替换这五个模块后，Rocq 重新编译了不可避免性证明、组合四色定理和最终的 `four_color` 定理。[五份 Rocq 源码](rocq/) · [转换器](cert-generator/present_to_rocq.py) · [复验环境与步骤](cert-generator/WORKFLOW.md)

| 五个放电模块合计 | RSST | 本仓库 | 减少 |
|---|---:|---:|---:|
| Rocq 源码行数 | 13,770 | 3,512 | 74.50% |
| 源码字节数 | 613,611 | 178,693 | 70.88% |
| 编译后 `.vo` 字节数 | 1,969,262 | 599,512 | 69.56% |

表中只统计替换的五个模块。验证器还会在 `H` 内部继续分情况。例如首图右侧的 16 个 `H` 在原版 C 验证器中调用了 2,683 次 `Reduce`，左侧的 53 个 `H` 调用了 1,237 次。

我们还试过让每棵树只从它实际命中的构型中匹配。Rocq 仍能验证完整证明，但为各子集补上可约性证明后，五个模块共 3,877 行。[筛选实验与复现方法](DEVLOG.md#只用每棵树命中的构型)

## 这些树是怎样找到的

确定性生成器先构造了五份能通过核验的证明。随后，图神经网络 GIN 从自身搜索中学习哪些分裂更有希望。搜索器用两侧实际得到的子树长度比较候选，还能把不同轮次发现的分支重组成更短的整树。[确定性证书](cert-generator/found/MANIFEST.md) · [生成器源码](cert-generator/gen.c)

实验 714 从空树出发，首轮得到 3,773 行，继续探索后降到 3,635 行。表中的 **3,487 行** 汇集了多次实验的成果。能否把这些经验学回模型，让它从空树稳定生成同样短的证书，仍是开放问题。[实验对照](DEVLOG.md)

前人也研究过选择分支、合并放电情形和重建局部证明。我们逐路径比较了两套公开证书，发现构型数量减少时，放电树仍可能变长。[文献调研与逐树复算](research/related-work.md)

## 复验

按[环境说明](cert-generator/WORKFLOW.md)准备 Rocq 和 fourcolor 后，在 Linux 或 WSL 的仓库根目录运行以下命令。

```sh
sh cert-generator/check-records.sh --full
```

脚本逐份核验两套 C 程序的结果和 Rocq 引理，再用五份新引理重编后续证明并打印定理所依赖的假设。生成的脚本、编译产物和日志保存在 `cert-generator/out/`。[检查脚本](cert-generator/check-records.sh) · [复核器源码](cert-verifier/rv_discharge.c) · [单份核验](cert-generator/WORKFLOW.md)

## 证明与来源

RSST 的原程序和数据附有学术研究用途许可。这里统计的是不可避免性证明中这五棵树的显式指令数。每条叶指令内部的验证工作量各有差异，验证时间需要另行测量。[原论文](https://doi.org/10.1006/jctb.1997.1750) · [放电说明](https://arxiv.org/abs/1401.6485) · [代码来源与许可](rsst/README.md) · [规则](rsst/code/rules) · [构型](rsst/code/unavoidable.conf)
