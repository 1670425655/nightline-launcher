# NIGHTLINE Launcher

一个纯前端、单文件的游戏启动器界面。为开放世界城市游戏设计，替代「卡片墙 + 角色大头像」那类传统布局。

没有框架、没有构建步骤、没有后端。双击 `index.html` 就能跑。

![desktop](docs/preview-desktop.png)

## 特性

- **竖向编号导航**：01 STORY / 02 ONLINE / 03 GARAGE / 04 SYSTEM，每条带独立文案、坐标、状态数据
- **全屏电影感主视觉**：四个模式各自一张原创剧照，切换时交叉淡入并缓慢推近
- **仪表盘式控制带**：帧率限制（24–120）、垂直同步（OFF / ON / HALF）、画质档（电影 / 均衡 / 原始）实时联动估算帧率
- **启动序列**：六步日志逐条打出、进度推进、结束时给出配置文本
- **参数抽屉**：开关组、界面语言、可执行路径、配置预览与一键复制
- **手柄支持**：Gamepad API 轮询，16 键实时点亮，`START` 直接触发启动序列，接入/断开有提示
- **中英双语**：右上或参数抽屉内一键切换，界面文案、模式说明、启动日志同步更换，选择写入 localStorage
- **主题换色**：三套强调色（lime / amber / ice），顶栏小圆点即点即换，帧时间曲线同步取色
- **键盘操作**：`1`–`4` 切模式，`Enter` 启动，`Esc` 关闭浮层
- **响应式**：桌面为左侧竖排导航，移动端自动收为横向标签 + 堆叠控制带

## 使用

```bash
git clone <repo>
cd nightline-launcher
open index.html        # macOS
# 或起一个静态服务
python3 -m http.server 8080
```

## 目录

```
.
├── index.html          # 全部结构、样式、逻辑（内联，无外部依赖）
├── assets/             # 四张原创剧照
└── docs/               # 预览图
```

字体走 `miaoda.feishu.cn` 自托管镜像（Barlow Condensed + JetBrains Mono），断网时回退到系统字体，页面仍然成立。

## 定制

所有设计变量集中在 `:root`：

```css
--acid: #d8ff3e;   /* 主强调色 */
--ink:  #05070a;   /* 底色 */
--rail: 104px;     /* 左侧导航宽度 */
--console: 112px;  /* 底部控制带高度 */
```

换品牌只需改 `<title>`、`.brand-name`、`.brand-mark` 三处；主题在 `ACCENTS` 里加一条就能多一套配色；模式内容在 `MODES` 数组里，加一项就多一个模式（超过四个需微调 `.rail` 高度分配）；文案在 `STR.zh` / `STR.en` 两张表里，加语言就是加一张表。

用户偏好存在 localStorage：`nl.lang`（zh / en）、`nl.theme`（acid / amber / ice）。

## 关于「启动」

这是一个 **UI 原型**，不是能拉起进程的运行时：

- 浏览器无法执行本地程序，`启动序列` 走完只会给出配置文本，不会真的启动游戏；
- 页面里的 `-maxfps` / `-vsync` 等键名是示意，实际拼写以你所对接的运行时为准，别直接当文档用。

如果要接真实后端，把 `runSequence()` 末尾的收尾逻辑换成一个 `fetch('/api/launch')` 即可。

## 更新

**v1.1**

- 手柄：`padLoop()` 每帧读 `navigator.getGamepads()`，按键条实时高亮，`START`（button 9）触发启动序列
- 双语：`STR` 字典 + `renderChrome()` 统一渲染，切换后模式文案与启动日志一起换
- 主题：`ACCENTS` 三套强调色，改 CSS 变量 + 重绘曲线
- 修：帧时间曲线原先取 `getComputedStyle` 颜色导致近乎不可见；初始曲线恒定被画成一条平线

**v1.0**

- 首版：竖向导航、电影感主视觉、仪表盘控制带、参数抽屉、六步启动序列

## 素材与许可

- 代码：MIT，见 `LICENSE`
- 四张剧照：由 AI 生成，用于本项目的界面演示。可随项目一起分发，但不构成对任何真实地点、人物或产品的描绘。

本项目与 Rockstar Games、Take-Two Interactive 无任何关联，未使用其代码、美术或商标资源。游戏名称、发行商名称等商标归各自所有者。
