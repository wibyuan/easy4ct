# GIN 放电树证书

五份文件共 **3,671 行**，其中 **3,661 个树节点**。2026-12-14 逐份通过 RSST 原版 `discharge` 和项目复核器 `verify_rv`。每个行数都包含首行 `Degree` 和末行 `Q.E.D.`。

| 中心度数 | 当前证书行数 | 树节点 | RSST 行数 | 确定性生成器行数 | 首次取得本版本的实验 |
|---:|---:|---:|---:|---:|---|
| 11 | [59](present11) | 57 | [343](../../rsst/code/present11) | [171](../found/present11-gen) | `d11-near-215-from67/pass-1` |
| 10 | [257](present10) | 255 | [867](../../rsst/code/present10) | [519](../found/present10-gen) | `global-pool-579/d10/round-0` |
| 9 | [845](present9) | 843 | [2,809](../../rsst/code/present9) | [3,633](../found/present9-gen) | `global-pool-629/d9/round-0` |
| 8 | [1,361](present8) | 1,359 | [4,425](../../rsst/code/present8) | [12,625](../found/present8-gen) | `global-pool-634/d8/round-0` |
| 7 | [1,149](present7) | 1,147 | [5,301](../../rsst/code/present7) | [30,667](../found/present7-gen) | `global-pool-634/d7/round-0` |
| **合计** | **3,671** | **3,661** | **13,745** | **47,615** | |

## 来源

GIN 用自身搜索产生的样本训练。d11 从已有的 67 行自生成证明出发，重新搜索邻近分支得到 59 行。d10 组合了实验 574、577 与 575 的结果，d9 组合了 627、628 与 626 的结果。d8 和 d7 来自实验 634，合并了两次从空树开始的搜索（632、633）和此前的 630。实验编号用于追溯各次搜索。五份纪录来自多次搜索和重组。[研究记录](../../DEVLOG.md)

## 复验

在 Linux 或 WSL 的 Git 工作区根目录运行以下命令。脚本编译两套程序，逐份核验当前五棵树，并统计原版和当前版的行数、节点数。预期输出五次 `VERDICT: PASS`，验证副本和日志位于 `cert-generator/out/`。[检查脚本](../check-records.sh) · [判定条件](../verify.sh)

```sh
sh cert-generator/check-records.sh
```

<details>
<summary>输入与证书的 SHA-256</summary>

按仓库中的 LF 文件计算。在仓库根目录可用 `sha256sum` 核对。

| 文件 | SHA-256 |
|---|---|
| [rules](../../rsst/code/rules) | `4a511a1df9392a7af6253bfcf4dab9bf96ea9a080465abd0b12b57788a6c3dee` |
| [unavoidable.conf](../../rsst/code/unavoidable.conf) | `1c92fc280a9b384f736b94077fc59aac75e3d830d441ffd2d18683ee4b524e84` |
| [present11](present11) | `52721642481a075ac261a300846f49f4c73570fc3dcea7e60e5dec42766af497` |
| [present10](present10) | `4fb8ca438287dc6fbe038c1904820dfd85d5b9dd740a8843a14057abe622deaa` |
| [present9](present9) | `57fcc734f17a2a2793e3a1ca36cf76b55bf0a2736096a4018c52cc9d1641b6b8` |
| [present8](present8) | `3da6411e0a63bbc5359626b46f4aade226c04960c6a807456d43a26752f8e008` |
| [present7](present7) | `678402960e023a33ac266a2445cc50fe1fa4230a9546004196d05380e18f6392` |

</details>

## 历史权重

`weights/` 中的三个文件对应提交 `b4d0dea` 的局部搜索。该批实验使用了各自的起始树和随机种子。复验本页的五份证书只需要上面的程序和输入。当前纪录的完整训练与搜索环境尚未发布。[旧版证书和实验编号](https://github.com/wibyuan/easy4ct/blob/b4d0dea64477e92b3d8b60938877fc082be7b773/cert-generator/GIN-found/MANIFEST.md)

| 文件 | 用途 | SHA-256 |
|---|---|---|
| [parent.pt](weights/parent.pt) | 局面编码和基础分数 | `23b9192fd3fffb56ce32f116da779112458a15ddf9bf3223c9b234beca32d247` |
| [cut.pt](weights/cut.pt) | 分裂位置和阈值排序 | `ebf54acc63a415df06a33e531a6ec3c9633b6d083779f9e11bd61008e815f22c` |
| [direction.pt](weights/direction.pt) | 两侧分支的探索顺序 | `79e110e270e63aa7580b01a6fb9725da054a1d7fc703eb04cd5336e3c2fc0b49` |
