# found/ 证书清单

`found/` 根目录中的 `presentN-gen` 是各度数当前采用的 canonical 证书。每份文件都可以直接交给 RSST 原版 `discharge` 和项目复核器验收。对应的 `.orig.log` 与 `.rv.log` 是两次验收日志。

| 文件 | 度 | 行数 | 生成方式 | 验证 |
|---|---:|---:|---|---|
| present7-gen | 7 | 30667 | `edge + cycles`，L11 上限 | RSST 原版 + `verify_rv` 双验收 PASS |
| present8-gen | 8 | 12625 | `edge + cycles`，L11 上限 | RSST 原版 + `verify_rv` 双验收 PASS |
| present9-gen | 9 | 3633 | `edge + cycles`，L9 上限 | RSST 原版 + `verify_rv` 双验收 PASS |
| present10-gen | 10 | 519 | `edge + cycles`，L9 上限 | RSST 原版 + `verify_rv` 双验收 PASS |
| present11-gen | 11 | 183 | `edge + cycles`，L9 上限 | RSST 原版 + `verify_rv` 双验收 PASS |

行数包含 `Degree` 首行和 `Q.E.D.` 末行。RSST 官方对照为 d7=5301、d8=4425、d9=2809、d10=867、d11=343。

这组证书来自同一套 `edge + cycles` 生成逻辑。d10 的 519 行和 d11 的 183 行与 d9 的 3633 行属于同一 L9 口径。d11 的其他深度实验不放入这组 canonical 文件。
