# GTA5 12.3 IPA 源码恢复交付说明

## 结论

输入包是一个 arm64 iOS 原生应用包，Payload 为 `GTAV.app`，主可执行文件为 `GTA5`。包内没有随包分发的 C/C++/Objective-C 原始源文件或 Xcode 工程；因此本交付将可恢复信息整理为一个可复现的静态逆向工程，而不是把二进制伪装成“已还原的原始源码”。

## 输入指纹

- 文件：`GTA5-12.3号版.ipa`
- SHA-256：`f88ffc709649f3195a00b77c35e45e399520ce80471b73d3e1a9c2d7206877ec`
- ZIP 条目：80
- Payload：`GTAV.app`
- 主程序：`GTA5`
- 架构：arm64
- Info.plist：bundle id `com.macport.gtav`，版本 `1.0`，build `29`，最低系统 `15.0`
- 构建标记：`MacportBuildDate=20261204`，`BlackportOnlineRevision=3`，支持 server protocol `1/2/3`

## 包结构

| 组件 | 作用推断 |
|---|---|
| `GTA5` | 主程序，含启动、RAGE 运行时、联机脚本、训练器/兼容入口和渲染调用 |
| `Frameworks/libgtacompat.dylib` | Macport/Blackport 兼容层、启动器 UI、训练器 UI、角色创建器和会话 UI |
| `Frameworks/ScriptHookV.dylib` | ScriptHook/扩展桥接、帧回调、菜单和崩溃保护入口 |
| `Frameworks/Menyoo.shv.dylib` | Menyoo 扩展菜单、实体/载具/传送/任务相关接口 |
| `Frameworks/winemetal.dylib` | Wine 到 Metal 的图形适配层 |
| `Frameworks/d3d11.dylib`、`dxgi.dylib` | D3D11/DXGI 到 Metal 的接口层 |
| `Frameworks/libgtamsl.dylib` | DXVK/AMSL/SPIR-V shader 处理链 |
| `Frameworks/libmonosgen-2.0.dylib`、`libcorlib-*.dylib` | Mono/.NET 运行时 |
| `metal_shaders.pack`、`metal_pipelines.txt` | Metal shader 与 pipeline 缓存/预热数据 |
| `launcher_template.json`、`launcher_zh-Hans.json` | 启动器、训练器和角色创建器文本资源 |

## 自动生成的工程

`recovered/` 是主要交付目录：

- `maps/*.tsv`：302,852 个定义符号按 `launcher`、`trainer`、`online`、`render`、`runtime`、`other` 分组。
- `disasm/*.S`：各主要 Mach-O 的关键符号 arm64 指令窗口。
- `targeted/`：面向启动器、训练器、联机和渲染的重点函数反汇编与 JSON 地址表。
- `include/*.objc.h`：从 `libgtacompat.dylib` 与 `ScriptHookV.dylib` 的 ObjC 元数据恢复的类、实例变量和方法签名。
- `include/recovered_registry.h`、`src/recovered_registry.cpp`：可编译的符号元数据注册器。
- `CMakeLists.txt`：只构建元数据查看器，不链接原始 GTA 二进制。

## 重点定位结果

### 启动器/训练器

`libgtacompat.dylib` 中存在下列命名入口，可在 `recovered/maps/trainer.tsv` 与 `recovered/targeted/Frameworks__libgtacompat.dylib.json` 中按地址查找：

- `_compat_TakeCheat`
- `_compat_TakeTrainerCommand`
- `_compat_TrainerQueueCommand`
- `_compat_TrainerToggles`
- `_compat_SetTrainerVehicles`
- `_compat_SetTrainerInteriors`
- `_compat_SetTrainerVehicleMods`
- `_compat_SetTrainerClothes`
- `_compat_SetTrainerWeapon`
- `_compat_SetTrainerGuards`
- `_compat_SetTrainerPeds`
- `_compat_TrainerSavePlace`
- `__ZL17TrainerCategoriesb`
- `__ZL12PageSectionsi`
- `-[CMTrainerController refreshSessionAccess]`

关键字符串还包含 `god`、`neverWanted`、`infiniteAmmo`、`invincibleVehicle`、`superJump`、`explosiveBullets`、`freezeTime`、`keepWeather`、`hideHud`、`telekinesis` 等训练器配置键。

### 联机/差事 UI

可定位的 UI 和会话入口包括：

- `__ZL15OnlineHidesItemRK4Itemb`
- `__ZL9OnlineSectionP8NSStringS0_P7NSArrayIP5CMRowE`
- `__ZL9OnlineRowP8NSStringS0_S0_S0_`
- `__ZL11JobUiActionP8NSString`
- `__ZL14OnlineUiActionP8NSStringPU15__autoreleasingS0_`
- `_compat_OnlineAskJoinPassword`
- `_compat_SetSessionWeaponCatalog`
- `MPLauncherViewController`、`CMListController`、`CMPageController` 的 ObjC 方法

对应字符串包括 `ui:accountfriend`、`ui:joincode`、`Join with a code`、`Session password`、`Chat`、`appmpjoblistnew`、`fm_mission_controller`、`net_cloud_mission_loader` 等。

### 渲染/Metal

`GTA5`、`winemetal.dylib`、`d3d11.dylib`、`dxgi.dylib` 和 `libgtamsl.dylib` 的 `render` 分组包含大量 pipeline、shader、Metal、D3D11 和 DXGI 符号。`metal_pipelines.txt` 记录了 shader hash、输入布局、像素格式、采样数和 blend 配置，可与图形适配层的字符串引用结合定位。

### 扩展桥接

`ScriptHookV.dylib` 的导出入口包括 `_macport_addon_ui`、`_macport_addon_repack`、`_macport_addon_game`、`_ph_launcher_start`、`_ph_present_frame`、`_tune_on_frame`、`_crash_guard_start`。`Menyoo.shv.dylib` 中包含 `MenuInput`、`MenuPressTimer`、`Teleport`、`Spooner`、水面/实体和任务相关符号。

## 重现步骤

```sh
# 1. 重新扫描 IPA
node tools/scan.mjs --ipa GTA5-12.3号版.ipa --out DSH-Go/GTAV-12.3-source-analysis --all

# 2. 生成 Mach-O 段、符号、关键字符串和字符串引用
node tools/ipa-reverse-report.mjs DSH-Go/GTAV-12.3-source-analysis DSH-Go/GTAV-12.3-source-analysis

# 3. 生成恢复工程、符号分组和基础反汇编
node tools/build-recovered-project.mjs DSH-Go/GTAV-12.3-source-analysis DSH-Go/GTAV-12.3-source-analysis/recovered

# 4. 生成重点函数反汇编
node tools/targeted-disasm.mjs DSH-Go/GTAV-12.3-source-analysis DSH-Go/GTAV-12.3-source-analysis/recovered/targeted
```

## 电脑端继续工作

1. 解压配套的 `GTA5-12.3-binaries-and-indexes.tar.gz`，用 Hopper、Ghidra 或 IDA 加载其中 `binaries/GTA5` 或对应 dylib。
2. 导入源码恢复包 `recovered/maps/*.tsv` 中的地址和符号名。
3. 用二进制索引包 `artifacts/*key-xrefs.json` 跟踪关键字符串到函数的引用。
4. 先检查 `recovered/targeted/*.S`，再在反编译器中恢复调用约定和结构体类型。
5. 人工确认后的实现放入 `recovered/src/`；自动生成的 maps、disasm 和 artifacts 保持不覆盖。

## 构建元数据查看器

```sh
cmake -S recovered -B recovered/build
cmake --build recovered/build
./recovered/build/gtav_recovered_dump
```

该查看器只读出恢复的符号元数据，不会执行或链接 IPA 中的游戏代码。
