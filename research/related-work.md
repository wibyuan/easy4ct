# 谁尝试过缩短四色定理的放电树？

截至 2026-12-14，**前人已经做过分支选择、手工合并情形，以及对 RSST 局部证明的直接重建**。最接近的两项工作分别来自 Alexandre Talon 和 Juan De la Rosa。在本次核对的论文、代码和公开证书中，尚未找到另一组同时满足以下条件的公开结果。

1. 固定 RSST 原版的 32 条规则及同一份 633 构型文件。
2. 给出度 7 到 11 的五份完整 `present`，可交给原版 `discharge` 检查。
3. 五份证明合计少于原版的 13,735 个显式节点，并能逐份核对。

easy4ct 给出这样一组证书，合计 **3,477 个节点**。这个结果给出了固定输入下可达到的一个上界。最优长度仍然未知。检索对中文学位论文、未公开实现和私有实验的覆盖有限，首创性仍待更多证据。[五份证书与复验](../cert-generator/GIN-found/MANIFEST.md) · [原版数据](../rsst/code/) · [RSST 放电说明](https://arxiv.org/abs/1401.6485)

## 先看直接改树的工作

### De la Rosa 在原有证明上重建分支

Juan De la Rosa 的 *Four-Colour Theorem: Kempe-Span Theory & Reduced Unavoidable Sets*（2026 年 11 月，v1.0.2）提供了可下载的证明文件和技术报告。这是本次调研里最接近的实现。报告描述了一个重分支程序，能试探度数二分、可约性、对称复用和毂盖，也能把已有证明旋转、反射后限制到一个新局面。完成的替代子树会进入全局选择。[软件与报告](https://doi.org/10.5281/zenodo.24564628) · [重分支方法](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/report.md#L69-L71)

他的目标是用尽量少的构型覆盖证明所需的情形。固定规则的实验为 10,295 行提供替代方案，最终有 3,152 行选用替代方案。整数规划最小化的是「1,000 × 构型数 + 需要 C 可约性判据的构型数」。因此，选中 3,152 处替代的含义是证明发生了改写，要知道树的大小还需重数指令。这里的 C 可约性与 `present` 中表示分裂的 `C` 含义不同。[作者的目标函数与结果](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/report.md#L71)

我们下载了同一提交里的两组完整证书，只统计与 RSST 可对照的 7–11 度。下表逐文件计数，单位为树节点。RSST 与 easy4ct 使用相同的两个输入文件。De la Rosa 的两组证书各自使用经过调整的构型表，604 项版本还调整了放电规则。

| 中心度数 | RSST 原版 | De la Rosa 固定规则、633 项 | De la Rosa 调整规则、604 项 | easy4ct |
|---:|---:|---:|---:|---:|
| 11 | [341](../rsst/code/present11) | [363](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle/present11) | [363](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle/present11) | [57](../cert-generator/GIN-found/present11) |
| 10 | [865](../rsst/code/present10) | [997](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle/present10) | [1,017](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle/present10) | [251](../cert-generator/GIN-found/present10) |
| 9 | [2,807](../rsst/code/present9) | [3,191](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle/present9) | [3,293](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle/present9) | [799](../cert-generator/GIN-found/present9) |
| 8 | [4,423](../rsst/code/present8) | [5,545](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle/present8) | [5,901](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle/present8) | [1,275](../cert-generator/GIN-found/present8) |
| 7 | [5,299](../rsst/code/present7) | [6,001](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle/present7) | [6,285](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle/present7) | [1,095](../cert-generator/GIN-found/present7) |
| **合计** | **13,735** | **16,097** | **16,859** | **3,477** |
| 其中分裂 | 6,865 | 8,046 | 8,427 | 1,736 |

固定规则的版本与原版各有 633 项，按每条构型记录首行的标识取交集，共有 567 个标识相同。这个数只比较标识。逐路径比对又发现，两组外部证书都在原位置保留了全部 6,865 个原分裂及其条件，分别把 296 和 501 个原叶子进一步展开。于是两组证明分别多出 1,181 和 1,562 个分裂。这说明即使构型表更短，验证器要读的分支也可能更多。[固定规则文件包](https://github.com/jdlar1/four-colours/tree/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/bundle) · [604 项文件包](https://github.com/jdlar1/four-colours/tree/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/best_bundle) · [作者的逐度统计](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota_rules_v2/report.md#L57-L68)

报告另有一个覆盖 7–11 度的 628 项方案，改写了十一度树中的六处证明。我们独立重放新树时，恰好也省去了原表中相同的五项（从 1 开始编号的 8、12、14、19、21）。作者报告这五项各有一个六度见证，因此 628 项的结论限于上述五个中心度数。[原报告的编号与适用范围](https://github.com/jdlar1/four-colours/blob/0fc09124809e6239f94617a38eabc9aaa1056f06/four-colours/sota/report.md#L37-L41) · [本项目的构型统计](../README.md#毂盖内部的检查)

### Talon 在相同输入下研究怎样少分支

Alexandre Talon 在 2019 年博士论文的 §1.3.1 中用 RSST 数据重新实现了不可避免性搜索。一个局部平面图有许多尚未确定的度数区间。选哪个先细分，会决定下一步能否尽早命中构型，或从电荷上界判定整类情形。论文将效果表述为 “reducing the number of graphs we explore, hence reducing the running time”。所报告的目标是减少探索量和运行时间。该节没有给出五份新证书的整树节点对照。[论文档案](https://theses.fr/2019LYSEN079) · [正文第 16–17 页](https://arxiv.org/pdf/2002.11615#page=30)

论文源码包中的 `Source-discharging/exploration.cpp` 第 31–160 行处理轮缘区间的旋转、反射与复用，第 438–451 行选待定位置，第 469 行起细分。源码包所附原始五棵树合计 13,735 条指令。它直接涉及我们面对的决策问题，尤其能说明分支启发式已有先例。[arXiv 源码包](https://arxiv.org/src/2002.11615v1)

### Allaire 用一张图覆盖多个放电情形

Frank Allaire 的 2022 年预印本给出一个明确例子。七度中心的邻域 `7[606606xxx]` 中，三个待定位置各有三类度数。作者估计朴素枚举约有 3³/2 个主情形，借助表示度数大于 5 的星号、零流量条件和逗号合并子情形，压到四张图。四张图内部仍有分情况。它展示了如何把手工证明写得紧凑，采用的是另一套放电规则和表示。[第 24 页原文](https://arxiv.org/pdf/2208.10936v2#page=24) · [版本说明](https://arxiv.org/abs/2208.10936v2)

## 剪枝、形式化和共享表示

**Inoue 等，2026。** 在加强四色定理并寻找近线性时间染色算法的工作中，作者明确提出尽量减少细分次数。他们对第一圈度数按旋转去重，继而用电荷上界、强制规则和可约性剪枝。这里沿用的是 Steinberger 路线。较早的射影平面三边染色工作也给出了相关枚举算法。[2026 年 v4 §9.5](https://arxiv.org/pdf/2603.24880v4#page=35) · [§11.2](https://arxiv.org/pdf/2603.24880v4#page=44) · [2024 年附录 C.3](https://arxiv.org/pdf/2405.16586v1#page=67)

每个邻点有五种度数类别。根据 §11.2.2 的 Burnside 计数，中心度数 7–11 去旋转后分别有 11,165、48,915、217,045、976,887、4,438,925 种第一圈赋值，合计 5,692,937。复现实验记录中，`enumPossibleBadWheels` 的五个输出数为 5,439、6,790、3,285、626、8，合计 16,148。这两组数描述搜索中的候选集合。最终证书还要解释哪些候选可以一起排除，以及每次排除依据何在。[复现说明的原始数字](https://github.com/near-linear-4ct/instructions-for-checking-reproducibility/blob/82e20d89ba8927521e9e87135c02c85d08f66b18/README.md#L14-L18)

**把证明移到证明助手。** 在 Gonthier 的 Rocq 证明里，将 `Pcase`、`Hubcap`、`Reducible`、`Similar` 分别对应到 `C/H/R/S`，五棵树仍是 13,735 个节点。一个 Lean 4 实现为控制内核检查的峰值内存，把部分毂盖继续细分，按相应证明操作复算共 14,119 个节点，多 192 次二分。另一个公开补丁将七度的一条 `R` 换成一次分裂和两条 `R`，五树总数相应变为 13,737。[Rocq 证明](https://github.com/rocq-community/fourcolor/tree/c1d6b1cd5288bea4b067aac13cdde3c18dffe018/theories/proof) · [Lean 实现的内存说明](https://github.com/corun1024/4ct/blob/3db71e0a786a1f19be04c5266fe3d06fed216885/README.md#L201-L209) · [七度补丁](https://github.com/Kastikas/teoria-das-quatro-cores-25/blob/77e68d71672b005e3cc7632819f6b10380281e56/02_modelo_exato_leaf_deepening/patches_deg7.json)

**其他放电问题。** Stolee 的 ADAGE 在网格约束生成中按候选规则挑下一个未决顶点。Bakhodirkhodzhaev 的网格识别码工作则把六张电荷表写成共享子树的有向无环图。按其定义递归展开可数得 22,736 个节点，按可达定义去重为 1,095 个。这种共享能缩短存储表示。RSST 格式提供的复用指令 `S` 另有对称与路径条件，最终仍需按原语法输出。[ADAGE 选点代码](https://github.com/derrickstolee/ADAGE/blob/04f40d6b31d8/src-grids/ConstraintGenerator.cpp#L433-L469) · [识别码论文与软件](https://doi.org/10.5281/zenodo.24652309) · [共享表定义](https://github.com/TimurAutomation/identifying-codes-archimedean/blob/d6414b10ea441cd3a7a421f6224048d072d31473/formalization/rhomb/RhombDagTablesR067.lean#L7-L24)

## 复算方法与证据范围

- 每份 `present` 去掉 `Degree` 与 `Q.E.D.`，每条 `C/H/R/S` 计一个节点。`C` 产生两个子情形，其余指令结束一个分支。五棵完整二叉树的节点总数等于分裂数的两倍加五。`S` 按一次引用计，毂盖的内部检查按一条 `H` 计。
- 逐路径比较时，从根读一条指令。遇到 `C`，先递归读下一层的第一棵子树，再在原层读第二棵子树。以左右路径为键，比较分裂位置和阈值。原叶路径在新树上变成 `C` 时，计一次叶子展开。文件里的 `L` 表示验证器当前层号。[原程序的读取逻辑](../rsst/code/discharge.c#L241-L281)
- 外部项目的节点数和路径差异来自公开文件的结构复算。外部验收状态引用相应作者的报告。本项目逐份运行了原版程序和项目复核器，输入与证书哈希随清单提供。[复验入口](../cert-generator/GIN-found/MANIFEST.md)

在相同规则、相同构型和同一原版验证器下，五棵树的显式二分从 6,865 次降到 1,736 次，减少 **5,129 次**。分支选择、局部重建和复用各自都有前人研究。[搜索与训练](../README.md#这些树是怎样找到的) · [证书与复验](../cert-generator/GIN-found/MANIFEST.md)
