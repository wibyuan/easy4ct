# GIN 放电树证书

五份证书均采用 RSST 的原始格式。行数包含首行 `Degree` 和末行 `Q.E.D.`。GIN 在自身搜索产生的数据上训练。生成这些版本时固定权重，由局部搜索尝试替代分裂，保留通过双验收的较短证明。

| 中心度数 | GIN 证书 | 确定性生成器 | RSST 原证书 | 实验记录 |
|---:|---:|---:|---:|---|
| 11 | [139](present11) | 171 | 343 | `d11-existing-proof-local-15102/sweep-4` |
| 10 | [367](present10) | 519 | 867 | `d10-local-wide-15201/sweep-1` |
| 9 | [1,779](present9) | 3,633 | 2,809 | `d9-existing-proof-local-15101/sweep-2` |
| 8 | [2,679](present8) | 12,625 | 4,425 | `d8-existing-proof-local-15101/sweep-3` |
| 7 | [2,275](present7) | 30,667 | 5,301 | `d7-local-rollouts-15001/sweep-4` |

在仓库根目录用 Linux 或 WSL 运行以下命令，逐份调用原版 `discharge` 和项目复核器 `verify_rv`。每份证书均应输出 `VERDICT: PASS`。

```sh
cc -std=gnu89 -O2 rsst/code/discharge.c -o rsst/code/discharge
make -C cert-verifier
for d in 11 10 9 8 7; do
    sh cert-generator/verify.sh "cert-generator/GIN-found/present$d" || exit 1
done
```

[确定性生成器证书和生成方式](../found/MANIFEST.md) · [RSST 原证书与输入文件](../../rsst/code/)
