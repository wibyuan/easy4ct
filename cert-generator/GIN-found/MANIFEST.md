# GIN 放电树证书

五份证书均采用 RSST 的原始格式。行数包含首行 `Degree` 和末行 `Q.E.D.`。GIN 在自身搜索产生的数据上训练。生成这些版本时固定权重，由局部搜索尝试替代分裂，保留通过双验收的较短证明。

| 中心度数 | GIN 证书 | 确定性生成器 | RSST 原证书 | 实验记录 |
|---:|---:|---:|---:|---|
| 11 | [139](present11) | 171 | 343 | `d11-existing-proof-local-15102/sweep-4` |
| 10 | [359](present10) | 519 | 867 | `d10-local-wide-15201/sweep-2` |
| 9 | [1,641](present9) | 3,633 | 2,809 | `d9-local-wide-15201/sweep-2` |
| 8 | [2,517](present8) | 12,625 | 4,425 | `d8-local-wide-15201/sweep-2` |
| 7 | [2,183](present7) | 30,667 | 5,301 | `d7-local-wide-15201/sweep-2` |

上述五份证书在局部搜索阶段共用 `d7-joint-sized-18-retry` 的三个 PyTorch 权重文件。每份初始证书及搜索种子也会影响最终结果。

| 文件 | 搜索中的作用 | SHA-256 |
|---|---|---|
| [parent.pt](weights/parent.pt) | 用 GIN 编码局面，并给候选分裂提供基础分数 | `23b9192fd3fffb56ce32f116da779112458a15ddf9bf3223c9b234beca32d247` |
| [cut.pt](weights/cut.pt) | 调整分裂位置和度数阈值的排序 | `ebf54acc63a415df06a33e531a6ec3c9633b6d083779f9e11bd61008e815f22c` |
| [direction.pt](weights/direction.pt) | 决定一次分裂的两侧先探索哪一侧 | `79e110e270e63aa7580b01a6fb9725da054a1d7fc703eb04cd5336e3c2fc0b49` |

在仓库根目录用 Linux 或 WSL 运行以下命令，逐份调用原版 `discharge` 和项目复核器 `verify_rv`。每份证书均应输出 `VERDICT: PASS`。

```sh
cc -std=gnu89 -O2 rsst/code/discharge.c -o rsst/code/discharge
make -C cert-verifier
for d in 11 10 9 8 7; do
    sh cert-generator/verify.sh "cert-generator/GIN-found/present$d" || exit 1
done
```

[确定性生成器证书和生成方式](../found/MANIFEST.md) · [RSST 原证书与输入文件](../../rsst/code/)
