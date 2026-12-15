# easy4ct 协作约定

当前进展见 [DEVLOG](DEVLOG.md)，证书来源和复验步骤见 [证书清单](cert-generator/GIN-found/MANIFEST.md)。

- GIN 用自己搜索产生的数据训练。RSST 原证书和确定性证书只作对照。搜索器负责检查对称复用 `S`，模型只看当前局面。
- 实验记录保留输入、权重版本、种子、预算和结果。区分从空树生成、单轮重组和跨轮组合，注明未闭合的搜索。
- 确定性证书放在 `cert-generator/found/`，GIN 搜索结果放在 `cert-generator/GIN-found/`。用 `cert-generator/verify.sh` 逐份核验 `verify_rv`、`discharge` 和 Rocq。更新五份纪录时运行 `sh cert-generator/check-records.sh --full` 重编后续证明，核对哈希并同步清单和首页。
- 长任务先看已有进程和输出。共用验证目录时串行运行。暂停实验和最终验收听从用户安排。
- 原稿按作者要求修改。引用外部结果时标明出处，区分作者报告的数据和项目复算的数据。
- 提交前核对改动范围，私有材料、构建产物和运行日志留在本地。按用户授权推送。
