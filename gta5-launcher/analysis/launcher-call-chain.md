# GTA5 12.3 启动器运行逻辑还原（基于反汇编）

> 证据来源：`libgtacompat.dylib` 字符串交叉引用（`*-key-xrefs.json`）、`GTA5` / `libgtacompat` 反汇编函数符号、`compat-接口重构.h` 的 ABI 面。
> 所有函数名/地址均来自二进制真实符号，非臆测。

## 1. 总体定位

GTA5 12.3 是一个 **iOS arm64 侧载包（IPA）**：启动器是 `libgtacompat.dylib` 里的 **UIKit 视图控制器 `MPLauncherViewController`**，游戏主体是 Mach-O `GTA5`（含 Blackport/Macport 沙盒逻辑）。两者通过 `_compat_*` 函数族（749 个游戏侧导入）通信。

启动器 = **数据驱动 UI**（`launcher_template.json` + `launcher_zh-Hans.json` 本地化 + `launcher-*.jpg/webp` 图片）+ **启动调用链状态机**。

## 2. 启动调用链（核心）

### 2.1 冷启动（进程首次拉起）

```
UIApplicationMain
  └─ Scene scene:willConnectToSession:options
       └─ launcher_wanted(UISceneConnectionOptions)        @libgtacompat 0xd4978
            ├─ 读 MACPORT_LAUNCHER_TIER                     (GPU 档位 / 2GB 机型)
            ├─ settings.xml 一次性迁移:
            │    • Windowed/VSync → Fullscreen/Off
            │    • DirectX 版本按 tier 降到 11 或 10 (argument buffers tier 1 → DX10)
            │    • Aspect Ratio Auto → 19.5:9
            │    • 移除 commandline.txt 的 benchmark 选项
            │    • 2GB 机型: 把低档位设置行写入 settings.xml (Low world streaming 300/96 → 400/96 MB)
            └─ bootlogo_show(view)                          @0x5264   // 显示 boot-logo-online.webp / launcher-logo.png
                  └─ (无图时) "[macport] boot logo: no picture in the app (ios/launcher/boot-logo-*.webp)"
       └─ launcher_present(vc, completion)                  @0xd5c5c
            └─ presentViewController: MPLauncherViewController
                  └─ "[launcher] shown"
```

- `L10nLoad` @0x717d4：读 `MACPORT_LAUNCHER_LANGUAGE`，加载 `launcher_zh-Hans.json` 等本地化。
- `MPLauncherConfig init` @0x79dd4 / `reloadData` @0xb3448：读 `launcher_template.json` 构建页面/卡片/分段（chips）。

### 2.2 用户选择并启动

**故事模式**（主界面选 Franklin/Trevor/Michael/Heist 卡片）：
```
-[MPLauncherViewController launchWithAccount:]             @0x9f0bc
  ├─ "[launcher] not saved: %s" / "[launcher] continue"
  ├─ 设 BLACKPORT_STORY_PROCESS                            (故事进程标记，影响 CNetwork::CheckNetworkAccess)
  ├─ if GTA VI: "[launcher] Grand Theft Auto VI"  → Gta6SetLaunch / Gta6Install
  └─ StartGameNow()                                        @0x1b0370  → 拉起游戏主循环
```

**GTA Online 沙盒**：
```
-[MPLauncherViewController launchOnline:creator:]          @0xa8ea0
  ├─ "[launcher] GTA Online%s: %s%s"
  ├─ DecideModeLocked()                                    @0x148b20  // 读 MACPORT_ONLINE (freemode/host/join/...)
  └─ StartGameNow()
```

**GTA VI 模式**（Beta：Jason & Lucia）：
```
Gta6Install(downloads)                                     @0xac664  // 下载/安装 GTA6 mod 文件
Gta6SetLaunch(true)                                        @0x9f8ac
  ├─ 写入 map.xml (useImportedMap) → UniversalMapLoaderApplyConfig  @0xdf1ac
  ├─ 切换 South Beach 地图开关 (mods/<name>)
  ├─ 从 100% 存档启动 (launcher-gta6-save.sav)
  └─ 加载 GTA6 角色卡片脚本 (Jason / Lucia)
```

### 2.3 游戏运行期

游戏主循环桥接：`_compat_RunMainEventLoop`（游戏每帧回调界面层事件）。

- **训练器**：
  - `MacportTrainerThread` @GTA5 0x100044ac4：训练器脚本线程。
  - `MacportTrainerTicker` @0x100046448：每帧 tick，`"[macport] trainer: %s"`。
  - `_compat_TakeTrainerCommand` → `MacportTrainerCommand` @0x100150934：命令分发（spawn/teleport/skin/weapon/cutscene/radio/…），未知命令 `"[macport] trainer: unknown command %s"`。
  - `_compat_TrainerToggles` / `MacportTrainerToggles` @0x10013c8e4：开关位域（`s_uToggles`），在线受限 `"[macport] trainer: switches off in GTA Online"`。
  - `_compat_TrainerOpenPage` → 打开训练器某页（`CMPageController` chip 分段）。
- **在线沙盒**：
  - `MacportOnlineUpdate` @0x1000ee9cc：在线状态每帧更新（`s_bWasInGame` 等）。
  - `MacportOnlineCommand` @0x100100740：在线命令（host/join/kick/mute/work/job/…）。
  - `DecideModeLocked`：`MACPORT_ONLINE` 环境决定模式。
- **脚本钩子**：`MacportShvLaunch` @0x100047190：启动 ScriptHookV 脚本线程（`macport_shv`）。

### 2.4 退出回启动器（游戏不杀，挂起）

```
游戏内 暂停菜单 → Exit Game
  └─ CPauseMenu::MacportReturnToLauncher                   @GTA5 0x1007d1dd8
        ├─ "[macport] Exit Game: the launcher"
        ├─ "[macport] launcher: %s"
        └─ 通知界面层 → launcher_present_resume(vc, block)   @0xd5924
              └─ "[launcher] shown after Exit Game (the game waits)"
                    → 再次 present MPLauncherViewController（游戏进程仍存活，可 Resume）
```

- `blackport_character_wait_before_launcher` @GTA5 0x10003f8e4：游戏侧在拉起前等待启动器就绪（静态 `since`/`requested`）。
- `Main_Prologue` @0x100004660：读 `-StraightIntoFreemode` 直接进在线自由模式。

## 3. 启动器 UI 结构（MPLauncherViewController）

顶部页面（分段 chips / tabs，由 `launcher_template.json` 描述，`CMPageController` 渲染 chip 分段）：

| 页面 | 关键内容 | 对应资源/字符串 |
|---|---|---|
| **Launcher** | 背景图、故事角色卡片（Franklin/Trevor/Michael）、Heist 卡、GTA Online 入口、GTA VI 卡（5 张） | `launcher-background.jpg`、`launcher-card-*.jpg`、`launcher-online-hero.jpg`、`launcher-gta6-1..5.jpg` |
| **GTA Online** | 模式 chips：Freeroam / Host / Join / Nearby / Creator / Jobs / Heists / Work；服务器、密码、麦克风 | `MACPORT_ONLINE*`、`[launcher] community server`、`server password` |
| **Trainer** | 分类 chips + 开关列表 + 命令输入；`trainerCategory/trainerChips/trainerAccentRGB/trainerBackdropOpacity/...` | `trainer_switches.json`、`trainer_places.json` |
| **Mods** | 导入脚本/OIV（`Mods` 页 → IMPORT MOD） | `_compat_ModAddon`、OIV 导入日志 |
| **Settings** | 语言、Renderer/DX、MSAA、竖屏模式、Tier(2GB)、社区服务器、密码、用户音乐、图形/存档导入 | `launcherLanguage`、`MACPORT_LAUNCHER_LANGUAGE`、`MACPORT_RENDERER`、`ApplyVerticalShape` |

`CMPageController`（@0x1bef8 起）方法：`initWithPage:` / `viewDidLoad` / `viewDidLayoutSubviews` / `chipsChanged` / `styleChips` / `stepChip:` / `rememberChip` / `list` —— 即"一个页面 + 顶部分段 chips + 列表"的通用容器，训练器和在线页都复用它。

## 4. 关键持久化 / 环境变量

| 变量/文件 | 作用 |
|---|---|
| `MACPORT_LAUNCHER_LANGUAGE` | 启动器语言 |
| `MACPORT_LAUNCHER_TIER` | GPU/内存档位（决定 DX 降级、2GB 设置） |
| `MACPORT_LAUNCHER_CHIP` | 分段 chip 记忆（上次选的页） |
| `MACPORT_ONLINE` / `_SERVER` / `_LISTED` / `_PASSWORD` / `_JOIN_PASSWORD` / `_SERVER_PASSWORD` | 在线模式与服务器 |
| `MACPORT_ONLINE_ID` / `_CODE` / `_NAME` | 在线身份（好友加入码） |
| `MACPORT_RENDERER` | 渲染器（DXMT / Metal 直接） |
| `BLACKPORT_STORY_PROCESS` | 故事进程标记 |
| `settings.xml` | 图形设置（启动器一次性迁移） |
| `launcher_template.json` / `launcher_zh-Hans.json` | UI 模板与本地化 |
| `trainer_switches.json` / `trainer_places.json` | 训练器开关与传送点（存于 Documents/Rockstar Games/GTA V/） |
| `commandline.txt` | 启动参数（`-StraightIntoFreemode`、`-multiSample` 等） |

## 5. 还原结论

启动器本质 = `MPLauncherViewController`（UIKit）+ `launcher_template.json` 数据驱动 + 上述状态机。游戏逻辑（60MB `GTA5`）无法随包分发/在此环境运行，但**启动器的界面、页面流转、启动调用链、训练器/在线调度入口都可以完整重建**，并通过一个可插拔的 `startGame()` 接口对接真实二进制。
