# NIGHTLINE iOS 壳

把一个原生 App 的外壳套在 `index.html` 上，产出**未签名 IPA**，交给全能签自签后装到手机上。

## 为什么需要这一层

全能签签的是 Mach-O 可执行文件。HTML 没有可执行体，把它改名成 `.ipa` 也签不了。所以这里走的是标准做法：编一个最小的 arm64 二进制（一个铺满屏幕的 WKWebView），把 `index.html` 原样塞进 `Payload/NIGHTLINE.app/`，打包成 IPA。签名、安装都由全能签完成。

壳只做四件事：建窗口、建 WKWebView、加载包内 `index.html`、隐藏 Home 指示条。

## 出包

仓库里的 `.github/workflows/build-ipa.yml` 会在 push 或手动触发时用 `macos-15-intel` 跑一次：

1. `swiftc -target arm64-apple-ios15.0` 编译 `main.swift`
2. 拷 `Info.plist` 和根目录的 `index.html` 进 app 包
3. `swift make-icon.swift` 画三张图标（失败不影响出包）
4. `zip` 成 `NIGHTLINE.ipa`，作为 artifact 上传

到 **Actions → build-ipa → 最新一次运行 → Artifacts** 下载 `NIGHTLINE-ipa.zip`，解压即得 `NIGHTLINE.ipa`（首次构建实测 34 秒）。

> 托管机标签别写 `macos-14`：本账号会被解析成 `macos-14-arm64-us-default`，直接因“configuration not supported”取消；`macos-13` 队列长时间卡住。`macos-15-intel` 实测可用。

本地 Mac 上等价命令：

```bash
SDK=$(xcrun --sdk iphoneos --show-sdk-path)
mkdir -p build/Payload/NIGHTLINE.app
xcrun -sdk iphoneos swiftc -target arm64-apple-ios15.0 -sdk "$SDK" -O \
  -o build/Payload/NIGHTLINE.app/NIGHTLINE ios-wrapper/main.swift
cp ios-wrapper/Info.plist index.html build/Payload/NIGHTLINE.app/
swift ios-wrapper/make-icon.swift build/Payload/NIGHTLINE.app
cd build && zip -qry NIGHTLINE.ipa Payload
```

## 全能签侧

1. 把 `NIGHTLINE.ipa` 弄到手机上（AirDrop、文件 App、网盘都行）
2. 全能签 → 导入 → 选这个 ipa
3. 用你自己的证书签：免费个人证书 7 天有效，付费开发者证书 1 年
4. 安装，桌面出现 NIGHTLINE 图标

改包名就改 `Info.plist` 的 `CFBundleIdentifier`（默认 `com.nightline.launcher`）；改显示名改 `CFBundleDisplayName`。

## 边界（重要）

- 这个 App 只是把启动器界面装进一个全屏 WebView，**依然不能启动 GTAV**。iOS 沙盒不允许一个 App 执行另一个 App 的主程序，那个包的 `CFBundleURLTypes` 也是空的，没有 URL Scheme 可以被唤起。签名解决的是"能不能装到手机上"，不是"能不能拉起游戏"。
- 主视觉图走网络（`media.doubao.com`），首次打开要联网；断网时那几张图是黑的，其余 UI 正常。
- 页面用 `file://` 加载，`localStorage` 在 WKWebView 里可能被限制，语言和主题的选择可能不会跨次保留；代码里已经做了降级，不会报错。
