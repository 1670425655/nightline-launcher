# NIGHTLINE Launcher

单文件、零依赖的游戏启动器界面。为开放世界城市游戏设计，刻意避开「卡片墙 + 角色大头像」那类传统布局。

纯前端：没有框架、没有构建步骤、没有后端。双击 `index.html` 就能跑。

## 特点

- **竖向编号导航** 01 STORY / 02 ONLINE / 03 GARAGE / 04 SYSTEM，每条带独立文案、坐标、状态数据
- **全屏电影感主视觉** 四个模式各自一张原创剧照，切换时交叉淡入并缓慢推近
- **仪表盘式控制带** 帧率限制（24–120）、垂直同步（OFF / ON / HALF）、画质档（电影 / 均衡 / 原始）实时联动估算帧率
- **启动序列** 六步日志逐条打出、进度推进，结束时输出配置文本
- **参数抽屉** 开关组、界面语言、可执行路径、配置预览与一键复制
- **键盘操作** `1`–`4` 切模式，`Enter` 启动，`Esc` 关闭浮层
- **响应式** 桌面为左侧竖排导航，移动端收为横向标签 + 堆叠控制带

## 使用

```bash
git clone https://github.com/1670425655/nightline-launcher.git
cd nightline-launcher
open index.html        # macOS
python3 -m http.server 8080   # 或起静态服务
```

## 结构

```
.
├── index.html   # 全部结构、样式、逻辑（内联，无外部依赖）
├── LICENSE
└── README.md
```

字体走 `miaoda.feishu.cn` 自托管镜像（Barlow Condensed + JetBrains Mono），加载失败时回退系统字体，页面仍然成立。剧照走 CDN 直链；需要离线时把外链换成本地 `assets/` 图片即可。

## 定制

设计变量集中在 `:root`：

```css
--acid:    #d8ff3e;  /* 主强调色 */
--ink:     #05070a;  /* 底色 */
--rail:    104px;    /* 左侧导航宽度 */
--console: 112px;    /* 底部控制带高度 */
```

换品牌改 `<title>`、`.brand-name`、`.brand-mark` 三处；模式内容在 `MODES` 数组里，加一项就多一个模式（超过四个需微调 `.rail` 的分配）。

## 关于「启动」

这是 **UI 原型**，不是能拉起进程的运行时：

- 浏览器无法执行本地程序，启动序列走完只会给出配置文本，不会真的启动游戏
- 页面里的 `-maxfps` / `-vsync` 等键名是示意，实际拼写以对接的运行时为准，不要当文档使用

要接真实后端，把 `runSequence()` 末尾的收尾替换成一次 `fetch('/api/launch')` 即可。

## 素材与许可

- 代码：MIT，见 `LICENSE`
- 四张剧照：AI 生成，随项目用于界面演示，不构成对任何真实地点、人物或产品的描绘

本项目与 Rockstar Games、Take-Two Interactive 无关联，未使用其代码、美术或商标资源。相关商标归各自所有者。
