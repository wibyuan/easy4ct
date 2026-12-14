# 复验放电树

在 Linux 或 WSL 的仓库根目录运行以下命令，编译核验程序，逐份检查五棵树并打印行数和节点数。日志保存在 `cert-generator/out/`。

```sh
sh cert-generator/check-records.sh
```

单份候选可以用 `sh cert-generator/verify.sh 文件路径` 复验。两份日志会写到候选文件旁边。每次通过都要求两个程序退出码为零，且各自输出确认行。[检查脚本](check-records.sh) · [单份核验](verify.sh) · [证书来源与哈希](GIN-found/MANIFEST.md)
