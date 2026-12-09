# found/ 证书清单

| 文件 | 度 | 行数 | 配方 | 生成实现哈希 | 验证 |
|---|---|---|---|---|---|
| present9-gen | 9 | 4413 | `GEN_EXT=1 GEN_MAJORM=1 GEN_NEGFIRST=1` | `c9c2079` | verify.sh 双验收 PASS |
| present10-gen | 10 | 643 | 同上 | `c9c2079` | verify.sh 双验收 PASS |
| present11-gen | 11 | 171 | `GEN_EXT=1 GEN_MAJORM=1` | `85059bb` | verify.sh 双验收 PASS |

## 已验收但未击败基线

| 文件 | 度 | 行数 | 配方 | 生成提交 | 验证 |
|---|---:|---:|---|---|---|
| [degree8-independent/present8](degree8-independent/present8) | 8 | 12625 | `edge + cycles`, L11 上限 | `187aa86` | `verify_rv` + 原版 `discharge` 双验收 PASS |
| [degree7-independent/present7](degree7-independent/present7) | 7 | 30667 | `edge + cycles`, L11 上限 | `187aa86` | `verify_rv` + 原版 `discharge` 双验收 PASS |

- 行数含首行 Degree 与末行 Q.E.D.；RSST 官方对照：present7=5301、present8=4425、present9=2809、present10=867、present11=343。
- 复现方式：`git checkout <哈希>` 后按配方经 `cert-generator/run.sh <d> <超时> <canddir>` 运行，
  输出与对应证书逐字节一致（确定性已实测：清理重构后的后续提交复跑同配方结果不变）。
- d8、d7 各有一份完整双验收证书，但分别为 12625 行和 30667 行，均高于 RSST 基线，因此不属于击败基线的结果；d9 也未达内部闸门（≈2809）。
