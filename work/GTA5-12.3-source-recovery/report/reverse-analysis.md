# GTA5 12.3 IPA 静态逆向分析

> 输入为只读解包副本；本报告不修改原始 IPA。二进制分析基于 arm64 Mach-O 的段、导出/符号表、明文字符串和字符串引用。

## 分析输入
- 解包目录: `DSH-Go/GTAV-12.3-source-analysis`
- 二进制文件数: 16
- 文本/资源文件数: 4

## Mach-O 总览

| 文件 | 大小 | 切片 | 符号 | 已定义 | 未定义 | 关键字符串 | 关键引用 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `Frameworks__Menyoo.shv.dylib` | 3.00 MB | 1 | 7311 | 7064 | 247 | 663 | 416 |
| `Frameworks__ScriptHookV.dylib` | 1.14 MB | 1 | 3570 | 3092 | 478 | 1181 | 170 |
| `Frameworks__d3d10core.dylib` | 0.07 MB | 1 | 63 | 22 | 41 | 27 | 2 |
| `Frameworks__d3d11.dylib` | 3.17 MB | 1 | 11705 | 11366 | 339 | 8740 | 430 |
| `Frameworks__dxgi.dylib` | 0.33 MB | 1 | 1017 | 881 | 136 | 322 | 25 |
| `Frameworks__libSystem.IO.Compression.Native.dylib` | 0.80 MB | 1 | 267 | 245 | 22 | 122 | 0 |
| `Frameworks__libSystem.Native.dylib` | 0.14 MB | 1 | 435 | 258 | 177 | 29 | 1 |
| `Frameworks__libSystem.Net.Security.Native.dylib` | 0.07 MB | 1 | 55 | 23 | 32 | 2 | 0 |
| `Frameworks__libSystem.Security.Cryptography.Native.Apple.dylib` | 0.10 MB | 1 | 279 | 104 | 175 | 58 | 2 |
| `Frameworks__libcorlib-aot.dylib` | 0.45 MB | 1 | 1933 | 1933 | 0 | 306 | 0 |
| `Frameworks__libcorlib-full.dylib` | 53.15 MB | 1 | 145921 | 145921 | 0 | 4658 | 0 |
| `Frameworks__libgtacompat.dylib` | 3.41 MB | 1 | 10610 | 9687 | 923 | 3742 | 402 |
| `Frameworks__libgtamsl.dylib` | 2.59 MB | 1 | 6283 | 6134 | 149 | 1019 | 390 |
| `Frameworks__libmonosgen-2.0.dylib` | 4.10 MB | 1 | 2265 | 1938 | 327 | 2800 | 4553 |
| `Frameworks__winemetal.dylib` | 25.44 MB | 1 | 46424 | 46017 | 407 | 6430 | 1006 |
| `GTA5` | 57.43 MB | 1 | 219360 | 218611 | 749 | 43105 | 12274 |

## 关键二进制角色

- `GTA5`: 主程序；包含 GTA/Blackport 启动与运行时逻辑、图形/平台适配调用点。
- `libgtacompat.dylib`: GTA 兼容层和启动器/UI 相关逻辑；优先查看其符号、字符串和引用。
- `Menyoo.shv.dylib`、`ScriptHookV.dylib`: 扩展/脚本桥接组件；保留导出符号与关键字符串索引。
- `winemetal.dylib`、`d3d11.dylib`、`dxgi.dylib`、`libgtamsl.dylib`: Wine/Metal/D3D 图形适配层。
- `libcorlib-full.dylib`、`libmonosgen-2.0.dylib`: Mono/.NET 运行时组件。

## 工程复原边界

- IPA 内没有 C/C++/Objective-C 原始源码、Xcode 工程、调试符号对应的完整源文件或可直接编译的工程。
- 本目录提供的是可复现的静态分析工程：输入清单、原始文本资源、Mach-O 二进制、段/符号/关键字符串/交叉引用索引和脚本。
- 要继续恢复为接近源码的伪代码，需要在电脑端使用 Hopper、Ghidra 或 IDA 加载 `binaries/` 下对应文件，并以本目录的索引作为定位入口。

## 复现命令

```sh
node tools/scan.mjs --ipa GTA5-12.3号版.ipa --out DSH-Go/GTAV-12.3-source-analysis --all
node tools/ipa-reverse-report.mjs DSH-Go/GTAV-12.3-source-analysis DSH-Go/GTAV-12.3-source-analysis
```

生成时间: 2026-12-08T10:35:16.129Z
