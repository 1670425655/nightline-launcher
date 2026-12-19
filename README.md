# NIGHTLINE — GTA V iOS Launcher

一个真正能拉起游戏的 iOS 原生启动器：界面为全新重写的 **NIGHTLINE** SwiftUI 启动器，引擎来自开源项目 [muguet-ios-build](https://github.com/iOSVNNews/muguet-ios-build)（Muguet，GPL-3.0-or-later，WASM AOT + Apple Metal，arm64，iOS 15+）。

> 之前的 `prototype/` 是纯前端 Web 原型（只能演示界面，不能启动游戏）；本仓库现在的主线是 `app/` + `dist/NIGHTLINE.ipa`，可以像正常游戏 App 一样导入数据并启动 GTA V。

## 关于「替换上传的启动器引擎」

上传的 `BlackportGTA5.ipa`（VPORT / Black Port）**不能**把引擎单独抽出来放进新启动器：

1. 它的启动器与引擎编译在同一套二进制里（`GTA5` 主程序 + `Frameworks/libgtacompat.dylib` 兼容层/启动器 + `winemetal`/`d3d11` 等），没有可独立链接的引擎模块，跨引擎的 ABI 与配置格式也不兼容；
2. 其二进制内嵌了作者声明：**不允许修改该 App 或其文件并再分发，也不允许逆向、打补丁或改动**；
3. 启动器带有 `This copy was altered` 完整性校验，改动资源会触发拦截。

因此本仓库改用 **muguet-ios-build 自带的开源 Muguet 引擎** 来真正启动游戏；界面则借鉴了上传启动器的信息架构（GAMES / DATA / SETTINGS / ONLINE 分页、一键预设、Play 启动、状态与控制台读数），用原生 SwiftUI 全部重新实现（未使用对方任何代码或美术资源）。

## 特性

- **原生 SwiftUI 启动器（NIGHTLINE）**：深空墨黑 + 酸性青柠配色，左侧 `01 GAME / 02 ONLINE / 03 GRAPHICS / 04 DATA` 竖向编号导航，底部仪表盘控制带
- **中英双语**：顶栏一键切换 `中文 / EN`，选择写入 `UserDefaults (nl.lang)`
- **启动序列浮层**：校验数据 → 写配置 → 挂载 Metal → 启动引擎，随后交给 Muguet 引擎渲染
- **游戏模式**：故事模式 / 沙盒模式，实时写入引擎 `config.json`
- **联机**：创建房间（房间码 / 密码 / PvP / 32·64 人）、房间码加入、公共大厅、局域网开房
- **画质预设与细粒度图形**：
  - 一键预设：`120 FPS` / `均衡` / `低内存` / `修复黑屏`
  - 帧率上限 30·60·120、分辨率缩放 35–100%、纹理质量、ProMotion 同步、深度优化
  - 阴影 / 阴影距离 / 反射 / 草地 / 水面 / 粒子 / 后处理 / 各向异性 / FXAA / 车流 / 行人 / 视距
- **HUD 与触控**：原 Muguet HUD 可视化布局编辑器（拖动、缩放、重置）、视角与瞄准灵敏度、瞄准方式、按钮透明度、静音
- **作弊码**：离线模式 33 条 GTA V 作弊码，中文/英文说明，一键发送
- **数据页**：游戏数据状态与 `.zip` 导入进度、存档分享/备份、诊断日志分享、开源署名
- **兼容性**：所有 `muguet_*` C 桥接符号与 `config.json` 字段保持与 Muguet 引擎逐字节兼容，未改动引擎启动逻辑

## 安装

1. 从 [dist/NIGHTLINE.ipa](dist/NIGHTLINE.ipa) 下载未签名 IPA（校验值见 `dist/NIGHTLINE.ipa.sha256`）
2. 用 **全能签 / ESign / Scarlet / Feather / TrollStore** 自签安装（Bundle ID：`com.nightline.launcher`，arm64，iOS 15.0+）
3. 侧载工具重新签名时，建议保留 `extended-virtual-addressing` 与 `increased-memory-limit` 权限（仓库里的 `app/ios/Muguet-sideload.entitlements` 已声明）

## 导入游戏数据（约 21 GB）

Muguet 引擎不包含任何 GTA V 游戏资产，需要你自己的兼容 `game.zip` 数据包：

- **方式 A（推荐，最快）**：在电脑上解压 `game.zip`，通过「文件」App / 爱思助手把解压出的 `data` 和 `b` 两个文件夹放到  
  `文件 App → 我的 iPhone → NIGHTLINE → game`（即 `.../NIGHTLINE/game/data` 与 `.../NIGHTLINE/game/b`）
- **方式 B**：启动器内点击「导入游戏数据 / IMPORT DATA」直接选择 `game.zip`，由 App 内解压（手机需预留约 42 GB 空间）
- 导完数据后回到 `01 GAME`，按底部 **启动游戏 / PLAY** 即可

存档位于 `文件 App → 我的 iPhone → NIGHTLINE → saves`，也可以在 `04 DATA` 里一键分享备份。

## 构建（GitHub Actions）

推送 `app/**` 或 `.github/workflows/build-ipa.yml` 会自动触发 `build-ipa`：

1. **swift typecheck**（约 1 分钟）：`swiftc -typecheck` 校验 `app/ios/Launcher.swift` + `plutil -lint Info.plist`
2. **unsigned ipa**：
   - `runs-on: macos-15-intel`（Xcode 16.4 / iOS SDK 18.x）
   - 安装 Rust `1.98.1` + `aarch64-apple-ios` 目标
   - 下载官方 `Muguet-v8.9.ipa`（SHA-256 校验）并从其 `__GAME` 段提取预编译游戏代码 `game.cwasm`
   - `cargo build --release --locked --no-default-features --target aarch64-apple-ios`，通过 `MUGUET_GAME_CODE` 把游戏代码嵌入 `__GAME` 段
   - 组装 `Payload/NIGHTLINE.app`（可执行文件、Info.plist、PkgInfo、AppIcon PNG），ad-hoc 签名并打包 IPA
   - 推送到 `main` 时自动提交 `dist/NIGHTLINE.ipa` 与 sha256，并上传 Actions artifact

> 注：原仓库 `download-wasm.cjs` 指向的 `game.wasm` 镜像已下线；构建改为复用本仓库 Releases 里官方 Build 8.9 IPA 的预编译 `__GAME` 段（与 `app/` 源码同版本引擎），无需再跑宿主编译器。

本地 macOS 如需 Xcode 工程，可 `cd app/ios && xcodegen generate`（`project.yml` 已更新为 NIGHTLINE 目标）。

## 目录

```
.
├── app/                      # Muguet 引擎 + NIGHTLINE 启动器源码（GPL-3.0-or-later）
│   ├── src/                  # Rust 引擎（WASM AOT + Metal + 联机 + 输入）
│   ├── ios/Launcher.swift    # NIGHTLINE 原生 SwiftUI 启动器（全部桥接 + 新界面）
│   ├── ios/Info.plist        # NIGHTLINE 包信息
│   ├── ios/AppIcon/          # 全尺寸应用图标
│   ├── ios/Assets.xcassets/  # 图标资源目录
│   ├── vendor/               # 带补丁的 wgpu-core
│   └── tools/extract_game_code.py
├── dist/NIGHTLINE.ipa        # 构建产物（未签名 IPA，由 CI 提交）
├── prototype/                # 旧版 Web 界面原型（仅存档）
└── .github/workflows/build-ipa.yml
```

## 许可与署名

- 引擎与原启动器：**Muguet**，作者 Constantin Clerc ([@c22dev](https://github.com/c22dev))，iOS 重建 [iOSVNNews](https://github.com/iOSVNNews/muguet-ios-build)，**GPL-3.0-or-later**（见 `LICENSE`、`app/LICENSE`）
- 本仓库的 NIGHTLINE SwiftUI 界面：同样以 **GPL-3.0-or-later** 发布，与引擎源码一同提供
- 本项目为开源非官方粉丝项目，与 Rockstar Games / Take-Two Interactive 无任何关联，不包含任何游戏资产、商标素材或美术资源
