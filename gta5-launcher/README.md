# GTA5 12.3 启动器重建（反编译 → 可运行源码）

基于上传的反汇编资料还原启动器运行逻辑，并用 AI 重新实现一个**可运行**的启动器，在此基础上继续完善。

## 交付物

```
gta5-launcher/
├── analysis/
│   └── launcher-call-chain.md      ← 还原出的启动器运行逻辑（启动调用链 + UI 结构）
├── web/                            ← 可直接运行的启动器原型（已浏览器验证通过）
│   ├── index.html / styles.css / app.js
│   └── data/                       ← 对应原版 launcher_template.json + 本地化
└── ios/                            ← 可打包 IPA 供「全能签」侧载的 iOS 工程壳
    ├── GTA5Launcher/               ← UIKit：MPLauncherViewController + LaunchChain
    ├── project.yml                 ← xcodegen 生成 .xcodeproj
    └── ipa-全能签安装.md            ← 签名安装完整步骤
```

## 立即运行（Web 原型，已验证）

```bash
cd gta5-launcher/web
python3 -m http.server 8123
# 浏览器打开 http://127.0.0.1:8123/index.html
```

流程：开机动画 → 启动器主界面（5 个标签页 + 故事/GTA6 卡片）→ 选卡片 → 开始游戏 → 运行中浮层 → 退出游戏 → 返回启动器。底部日志台按原版 `[launcher]` / `[macport]` 格式输出整条调用链。

## 打包成 IPA

见 [ios/ipa-全能签安装.md](ios/ipa-全能签安装.md)（需 Mac + Xcode 编译出 .ipa，再用全能签签名安装到 iPhone）。

## 还原依据

- 启动器真身：`libgtacompat.dylib` 里的 UIKit 控制器 `MPLauncherViewController`
- 启动调用链：`launcher_wanted → bootlogo_show → launcher_present → launchWithAccount:/launchOnline: → StartGameNow → (游戏) → MacportReturnToLauncher → launcher_present_resume`
- 训练器：`_compat_TakeTrainerCommand → MacportTrainerCommand`；在线：`MacportOnlineUpdate/Command`
- 所有方法名/地址均来自二进制真实符号（见 analysis 文档）
