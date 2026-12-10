# GTA5 12.3 源码恢复工程（静态分析产物）

这个目录由 IPA 的 arm64 Mach-O 静态分析结果生成，目标是把原始包整理成电脑端可继续工作的逆向工程入口。

## 已恢复内容

- `maps/*.tsv`: 按二进制和子系统分组的定义符号，包含地址、原始符号名和可读标签。
- `disasm/*.S`: 关键函数的 arm64 指令摘录；每段保留有限窗口，方便在 Hopper/Ghidra/IDA 中快速跳转。
- `include/*.objc.h`: 从 Mach-O Objective-C 元数据恢复的类、实例变量和方法签名。
- `include/recovered_registry.h` 与 `src/recovered_registry.cpp`: 可编译的符号元数据注册器，不替代原始游戏实现。
- `../binaries/`: 原始 IPA 中提取的 Mach-O 文件；`../source-verbatim/`: 明文 plist、JSON 和 Metal pipeline 清单。

## 组件定位

- `GTA5`: 主程序，含 Blackport/Macport 启动、运行时、联机和渲染相关符号。
- `libgtacompat.dylib`: 启动器、训练器 UI、角色创建器、联机会话 UI 及兼容层入口。
- `ScriptHookV.dylib` / `Menyoo.shv.dylib`: 脚本桥接和扩展菜单组件。
- `winemetal.dylib` / `d3d11.dylib` / `dxgi.dylib` / `libgtamsl.dylib`: 图形适配和 shader 管线。
- `libmonosgen-2.0.dylib` / `libcorlib-*.dylib`: Mono/.NET 运行时。

## 电脑端继续反编译

1. 解开配套的 `GTA5-12.3-binaries-and-indexes.tar.gz`，用 Hopper、Ghidra 或 IDA 打开其中 `binaries/GTA5` 或对应 dylib。
2. 将本工程 `maps/trainer.tsv`、`maps/online.tsv`、`maps/render.tsv` 导入为地址/名称索引。
3. 使用配套二进制索引包 `GTA5-12.3-binaries-and-indexes.tar.gz` 中的 `artifacts/*key-xrefs.json` 与工程 `disasm/*.S` 导航关键字符串和函数。
4. 重新命名和补充类型后，把人工确认的实现放进 `src/`，不要覆盖自动生成索引。

## 构建元数据查看器

`recovered_registry.cpp` 只编译符号元数据，不链接原始 GTA 二进制：

```sh
cmake -S . -B build
cmake --build build
./build/gtav_recovered_dump
```

## 输入指纹

- IPA: GTA5-12.3号版.ipa
- SHA-256: f88ffc709649f3195a00b77c35e45e399520ce80471b73d3e1a9c2d7206877ec
- Payload: GTAV.app / GTA5
- 架构: arm64

IPA 本身没有原始 C/C++/Objective-C 源文件，因而这里交付的是可复现的源码恢复工程和分析索引，而非声称恢复出未随包分发的原始源码。
