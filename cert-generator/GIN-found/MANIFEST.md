# GIN 放电树证书

五份文件共 **3,487 行**，其中 **3,477 个树节点**。2026-12-15 逐份通过 RSST 原版 `discharge`、项目复核器 `verify_rv` 和 Rocq。每个行数都包含首行 `Degree` 和末行 `Q.E.D.`。

| 中心度数 | 当前证书行数 | 树节点 | RSST 行数 | 确定性生成器行数 | 首次取得本版本的实验 |
|---:|---:|---:|---:|---:|---|
| 11 | [59](present11) | 57 | [343](../../rsst/code/present11) | [171](../found/present11-gen) | `d11-near-215-from67/pass-1` |
| 10 | [253](present10) | 251 | [867](../../rsst/code/present10) | [519](../found/present10-gen) | `global-pool-683/d10/round-0` |
| 9 | [801](present9) | 799 | [2,809](../../rsst/code/present9) | [3,633](../found/present9-gen) | `global-pool-717/d9/round-0` |
| 8 | [1,277](present8) | 1,275 | [4,425](../../rsst/code/present8) | [12,625](../found/present8-gen) | `global-pool-717/d8/round-0` |
| 7 | [1,097](present7) | 1,095 | [5,301](../../rsst/code/present7) | [30,667](../found/present7-gen) | `global-pool-717/d7/round-0` |
| **合计** | **3,487** | **3,477** | **13,745** | **47,615** | |

## 来源

GIN 用自身搜索产生的样本训练。d11 从 67 行自生成证明出发，重新搜索得到 59 行。d10 来自实验 683。d9、d8 和 d7 来自实验 717，将实验 712 和 714 的闭合分支与 715 的结果重组。[搜索与训练](../../README.md#这些树是怎样找到的)

## 复验

按[环境说明](../WORKFLOW.md)准备 fourcolor 后，在 Linux 或 WSL 的 Git 工作区根目录运行以下命令。预期输出五次 `VERDICT: PASS`，随后重编至 `four_color`。五个 Rocq 模块合计 3,512 行，源码 178,693 字节。验证副本、生成的证明和日志位于 `cert-generator/out/`。[检查脚本](../check-records.sh) · [判定条件](../verify.sh)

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
| [present10](present10) | `9c2a2eae4655aa48ff6950e68f5f38080250bf5ffd5489b5de16900fd9627d83` |
| [present9](present9) | `b854cf075a44aaf444a67495e9431910706a420576673500ea4f2d8834b0f57c` |
| [present8](present8) | `e81b38047342564a3a45c076c1c4645dae1c96efcb99e9eeba93b899e122a21b` |
| [present7](present7) | `9c120b59030cef63de11f5eeb98bcd990ebceb3de7f17c05912fbc1dec77d742` |

</details>

## 历史权重

`weights/` 中的三个文件对应提交 `b4d0dea` 的局部搜索。该批实验使用了各自的起始树和随机种子。复验本页的五份证书只需要上面的程序和输入。当前纪录的完整训练与搜索环境尚未发布。[旧版证书和实验编号](https://github.com/wibyuan/easy4ct/blob/b4d0dea64477e92b3d8b60938877fc082be7b773/cert-generator/GIN-found/MANIFEST.md)

| 文件 | 用途 | SHA-256 |
|---|---|---|
| [parent.pt](weights/parent.pt) | 局面编码和基础分数 | `23b9192fd3fffb56ce32f116da779112458a15ddf9bf3223c9b234beca32d247` |
| [cut.pt](weights/cut.pt) | 分裂位置和阈值排序 | `ebf54acc63a415df06a33e531a6ec3c9633b6d083779f9e11bd61008e815f22c` |
| [direction.pt](weights/direction.pt) | 两侧分支的探索顺序 | `79e110e270e63aa7580b01a6fb9725da054a1d7fc703eb04cd5336e3c2fc0b49` |
