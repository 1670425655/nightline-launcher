# 打包 IPA 并用「全能签」侧载安装

> **重要（当前已为你完成的方式）**：真正的 `.ipa` 必须用 macOS + Xcode 编译、并用 Apple 证书签名，这一步无法在没有 Mac 的环境里完成。因此已把启动器做成了 **PWA 并部署到公网**，你在 iPhone 上无需 Mac / Xcode / Apple ID 就能安装：
>
> 1. iPhone 用 **Safari** 打开：**https://37opmpq7fd3wsyoj5tk.traesite.cn**
> 2. 点底部 **分享** → **添加到主屏幕** → 添加
> 3. 桌面会出现「GTA V」图标，点开即全屏启动器（支持离线，无地址栏）
>
> 下面第 1~6 节是在你**以后有了 Mac** 时打包真 `.ipa` 的完整步骤。

## 0. 你需要

- 一台 **Mac**（必须，Xcode 只能在 macOS 上编译 iOS）
- **Xcode 14+**（App Store 安装）
- 一个 **Apple ID**：
  - 免费账号：可签，证书 **7 天过期**，需定期重签（全能签可一键重签）
  - 付费开发者账号（$99/年）：证书 1 年，设备数无限制
- 「**全能签**」客户端（Windows 或 Mac 版），用于重签 + 安装

## 1. 生成 Xcode 工程

```bash
# 安装 xcodegen（一次性）
brew install xcodegen

# 进入工程目录，生成 .xcodeproj
cd /path/to/gta5-launcher/ios
xcodegen generate
open GTA5Launcher.xcodeproj
```

> 工程已把 `../web/`（启动器 UI）作为蓝色文件夹资源打包进 App，运行时从 bundle 加载 `web/index.html`。

## 2. 配置签名

1. Xcode 左侧选中 **GTA5Launcher** 工程 → **TARGETS → GTA5Launcher → Signing & Capabilities**
2. 勾选 **Automatically manage signing**
3. **Team** 选你的 Apple ID（没有就点 Add an Account… 登录）
4. **Bundle Identifier** 改成唯一的，如 `com.yourname.gta5launcher`（不能和别人重复）
5. 顶部设备选 **Any iOS Device (arm64)**（不要选模拟器）

## 3. 编译出 .app

```bash
cd /path/to/gta5-launcher/ios
xcodebuild -project GTA5Launcher.xcodeproj \
  -scheme GTA5Launcher \
  -configuration Release \
  -destination 'generic/platform=iOS' \
  -archivePath build/GTA5Launcher.xcarchive archive
```

成功后得到 `build/GTA5Launcher.xcarchive`。

## 4. 导出 .ipa

```bash
xcodebuild -exportArchive \
  -archivePath build/GTA5Launcher.xcarchive \
  -exportPath build/export \
  -exportOptionsPlist <(printf '%s' '
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>method</key><string>development</string>
  <key>compileBitcode</key><false/>
  <key>signingStyle</key><string>automatic</string>
</dict></plist>')
```

> 免费账号用 `method=development`；付费账号想发给别人装用 `method=ad-hoc`（需先在开发者后台登记设备 UDID）。

产物：`build/export/GTA5Launcher.ipa`。

## 5. 全能签重签 + 安装

1. 打开全能签 → **导入 IPA** → 选 `GTA5Launcher.ipa`
2. 导入你的证书（`.p12`）和描述文件（`.mobileprovision`）：
   - 免费/付费证书都从 Xcode 导出：Xcode → Settings → Accounts → 选账号 → **Manage Certificates…** → 右键导出 `.p12`
   - 描述文件在 `~/Library/MobileDevice/Provisioning Profiles/`
3. 勾选要签的 App → **开始签名**
4. 手机用数据线连电脑 → 全能签里选设备 → **安装**
5. 手机上 **设置 → 通用 → VPN与设备管理** → 信任你的开发者证书 → 打开 App

> 免费证书 7 天后会闪退，在全能签里对同一个 IPA **重新签名 → 覆盖安装**即可，存档不丢。

## 6. 接入真实 GTA5 二进制（可选，进阶）

当前 `LaunchChain.startGameNow()` 只跑通状态机并打日志。要真正启动游戏：

1. 把原 `GTAV.app` 里的 `GTA5` 主二进制 + `Frameworks/*.dylib` + 资源放进 App bundle（或放到 App 沙盒 Documents）
2. 在 `LaunchChain.startGameNow()` 里用 `posix_spawn` / 子进程拉起 `GTA5`，并把 `MACPORT_*` 环境变量传进去
3. 游戏内 `Exit Game` 通过 `CPauseMenu::MacportReturnToLauncher` 回调 → 调用 `LaunchChain.returnToLauncher()` → 重新显示 `MPLauncherViewController`（游戏进程挂起）

这一步需要真机调试，建议先在 Mac 上用 Xcode 连 iPhone 跑通 UI，再接二进制。

## 常见问题

- **闪退**：多半是证书没信任或过期 → 手机设置里信任 / 全能签重签
- **Bundle ID 重复**：改成唯一字符串
- **xcodegen 找不到 web**：确认在 `ios/` 目录下执行，`../web` 必须存在
- **没 Mac**：可用云签服务（如蒲公英、各类在线签名）上传 `.ipa` 扫码安装，但免费证书仍 7 天有效
