# GIN 放电树证书

五份文件共 **3,195 行**，其中 **3,185 个树节点**。2026-12-19 逐份通过 RSST 原版 `discharge`、项目复核器 `verify_rv` 和 Rocq。每个行数都包含首行 `Degree` 和末行 `Q.E.D.`。

| 中心度数 | 当前证书行数 | 树节点 | RSST 行数 | 确定性生成器行数 | 首次取得本版本的实验 |
|---:|---:|---:|---:|---:|---|
| 11 | [59](present11) | 57 | [343](../../rsst/code/present11) | [171](../found/present11-gen) | `d11-near-215-from67/pass-1` |
| 10 | [231](present10) | 229 | [867](../../rsst/code/present10) | [519](../found/present10-gen) | `current-repartition-m13-20261219/d10/proof-231-repartition` |
| 9 | [711](present9) | 709 | [2,809](../../rsst/code/present9) | [3,633](../found/present9-gen) | `guided-846/d9/proof-711` |
| 8 | [1,185](present8) | 1,183 | [4,425](../../rsst/code/present8) | [12,625](../found/present8-gen) | `guided-862-d8-p834-m160/d8/proof-1185` |
| 7 | [1,009](present7) | 1,007 | [5,301](../../rsst/code/present7) | [30,667](../found/present7-gen) | `promote-current-20261219/d7/proof-1009` |
| **合计** | **3,195** | **3,185** | **13,745** | **47,615** | |

## 来源

GIN 用自身搜索产生的样本训练。搜索器在已有证明上尝试新的分裂，复用仍然适用的分支，并补齐剩余情形。与 12 月 15 日的 3,487 行版本相比，十度、九度、八度和七度分别缩短 22、90、92 和 88 行，共节省 292 行。[搜索与训练](../../README.md#这些树是怎样找到的) · [上一版清单](https://github.com/wibyuan/easy4ct/blob/cd664b506513d007a94897994246703ad1fb8145/cert-generator/GIN-found/MANIFEST.md)

下表记录取得当前证书的最后一轮搜索，位置按该轮输入文件的行号计算。

| 中心度数 | 输入 → 输出（行） | 本轮改动 |
|---:|---:|---|
| 11 | 67 → 59 | 从 GIN 自行生成的证明出发，重新搜索得到 59 行。 |
| 10 | 235 → 231 | 重新划分第 28 和 117 行开始的子树，分别从 13 条指令缩至 11 条、从 47 条缩至 45 条。 |
| 9 | 723 → 711 | 模型 839 提出 380 个分裂方案。尝试两种分支顺序后，第 67、195、560 行开始的子树分别节省 6、4、2 条指令。 |
| 8 | 1,187 → 1,185 | 模型 834 引导搜索，把第 1,088 行开始的子树从 23 条指令缩至 21 条。 |
| 7 | 1,011 → 1,009 | 重新划分第 380 行开始的子树，从 35 条指令缩至 33 条。 |

## 小子树扫描

2026-12-19，`killer_fast` 对上表五份输出逐一执行 `scan`，参数为 `cap=7`、`min_size=3`、`max_size=7`。每个分裂都有两个子节点，因此 7 条指令以内、含有分裂的完整子树只有下表三种大小。按子树根的位置计数，嵌套的子树分别计入。

| 中心度数 | 3 条指令 | 5 条指令 | 7 条指令 | 完成检查 |
|---:|---:|---:|---:|---:|
| 11 | 10 | 5 | 4 | 19 |
| 10 | 34 | 15 | 14 | 63 |
| 9 | 113 | 54 | 35 | 202 |
| 8 | 195 | 87 | 68 | 350 |
| 7 | 151 | 76 | 47 | 274 |
| **合计** | **503** | **237** | **168** | **908** |

在各自的入口条件下，908 处都完成了搜索，均未找到更短的替换。这个结果只涉及本次检查的小子树。

## 复验

按[环境说明](../WORKFLOW.md)准备 fourcolor 后，在 Linux 或 WSL 的 Git 工作区根目录运行以下命令。预期输出五次 `VERDICT: PASS`，随后重编至 `four_color`。五个 Rocq 模块合计 3,220 行，源码 155,770 字节。验证副本、生成的证明和日志位于 `cert-generator/out/`。[检查脚本](../check-records.sh) · [判定条件](../verify.sh)

```sh
sh cert-generator/check-records.sh --full
```

<details>
<summary>输入与证书的 SHA-256</summary>

按仓库中的 LF 文件计算。在仓库根目录可用 `sha256sum` 核对。

| 文件 | SHA-256 |
|---|---|
| [rules](../../rsst/code/rules) | `4a511a1df9392a7af6253bfcf4dab9bf96ea9a080465abd0b12b57788a6c3dee` |
| [unavoidable.conf](../../rsst/code/unavoidable.conf) | `1c92fc280a9b384f736b94077fc59aac75e3d830d441ffd2d18683ee4b524e84` |
| [present11](present11) | `52721642481a075ac261a300846f49f4c73570fc3dcea7e60e5dec42766af497` |
| [present10](present10) | `6ebc3fbc967bdc00f5696d2128e04f538e8ea07b248b190222aaf062eb7b54aa` |
| [present9](present9) | `8e54d6ad273b4132aa0b3d90a174cfacc10f2e2feda735db114f647a5b547c50` |
| [present8](present8) | `0f6df3a5c0dd0bc2b98641a9ab7c66c9135b42a3f2606c258af51be27343f471` |
| [present7](present7) | `e4c001ee48b39b44a30e1315f81d6bd19441d29327b27e08f52c6056550040e3` |

</details>

## 历史权重

`weights/` 中的三个文件对应提交 `b4d0dea` 的局部搜索。该批实验使用了各自的起始树和随机种子。复验本页的五份证书只需要上面的程序和输入。当前纪录的完整训练与搜索环境尚未发布。[旧版证书和实验编号](https://github.com/wibyuan/easy4ct/blob/b4d0dea64477e92b3d8b60938877fc082be7b773/cert-generator/GIN-found/MANIFEST.md)

| 文件 | 用途 | SHA-256 |
|---|---|---|
| [parent.pt](weights/parent.pt) | 局面编码和基础分数 | `23b9192fd3fffb56ce32f116da779112458a15ddf9bf3223c9b234beca32d247` |
| [cut.pt](weights/cut.pt) | 分裂位置和阈值排序 | `ebf54acc63a415df06a33e531a6ec3c9633b6d083779f9e11bd61008e815f22c` |
| [direction.pt](weights/direction.pt) | 两侧分支的探索顺序 | `79e110e270e63aa7580b01a6fb9725da054a1d7fc703eb04cd5336e3c2fc0b49` |
