# found/ 最短证书清单

| 文件 | 度 | 行数 | 配方 | 生成实现哈希 | 验证 |
|---|---|---|---|---|---|
| present9-gen | 9 | 4413 | `GEN_EXT=1 GEN_MAJORM=1 GEN_NEGFIRST=1` | `c9c2079` | verify.sh 双验收 PASS |
| present10-gen | 10 | 643 | 同上 | `c9c2079` | verify.sh 双验收 PASS |
| present11-gen | 11 | 171 | `GEN_EXT=1 GEN_MAJORM=1` | `85059bb` | verify.sh 双验收 PASS |

- 行数含首行 Degree 与末行 Q.E.D.；RSST 官方对照：present9=2809、present10=867、present11=343。
- 复现方式：`git checkout <哈希>` 后按配方经 `cert-generator/run.sh <d> <超时> <canddir>` 运行，
  输出与对应证书逐字节一致（确定性已实测：清理重构后的后续提交复跑同配方结果不变）。
- d9 未达内部闸门（≈2809），d8/d7 尚未产出——见 DEVLOG 2026-08-26 终局条目。
