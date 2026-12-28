<div align="center">

<h1>cuq<span style="color:#f2f2f2">.</span></h1>

**the image is the interface.**

一个把 [qView](https://github.com/jurplel/qView) 的图像引擎，重新做成 [Cue](https://github.com/tinypeep/cue) 式纯黑极简界面的 Windows 图片查看器。

[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-f2f2f2?style=flat-square)](LICENSE)
[![Windows x64](https://img.shields.io/badge/platform-Windows%20x64-2b2b2b?style=flat-square)](https://github.com/ZerooTTwo/Cuq/actions)
[![Build](https://img.shields.io/github/actions/workflow/status/ZerooTTwo/Cuq/windows.yml?branch=main&style=flat-square&label=build)](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml)

<img src="docs/cuq-home.png" alt="Cuq 首页" width="880">

</div>

---

## 关于 Cuq

Cuq 是 **qView 7.0 的社区衍生版**，不是换皮或简单改名的压缩包。它在保留 qView 的图像解码、缩放、旋转、动画、文件浏览、配置和安全模型的基础上，重做了整个外层体验，让它更接近 Cue 的气质：**纯黑画布、黑白灰的墨色层次、纤细的矢量图标、紧凑而克制的控件**。

> "the image is the interface." 图像就是界面。  
> 所以 Cuq 尽量把界面让给图片本身。

## 界面一览

|  | |
| --- | --- |
| <img src="docs/cuq-home.png" width="420" alt="首页：黑底白色 cuq. wordmark、紧凑操作按钮与最近打开卡片"> | <img src="docs/cuq-viewer.png" width="420" alt="查看器：无边框标题栏、图像画布和底部单行 HUD"> |
| **首页** — 纯黑画布、102px 像素 wordmark、42px 紧凑按钮、拖放区与本地最近历史卡片。 | **查看器** — 42px 无边框标题栏，底部 56px 单行圆角 HUD，细线图标与小型缩放标记。 |
| **全屏** — 图像铺满画面，HUD 静默隐藏，移动鼠标或滚轮时浮现，无操作后自动隐藏。 | **设置与关于** — 同一套黑白灰 QSS 与细线边框；小号字距、紧凑页脚与无衬线编辑式排版。 |

<p align="center"><img src="docs/cuq-fullscreen.png" alt="Cuq 全屏查看：图像铺满画面，HUD 静默隐藏" width="880"></p>

## 改版前后对比

第二轮 UI 重构把原先偏暖、偏大的像素装饰改成纯黑极简的 Cue 风格；四个页面使用同一组颜色、边框、字体层级和控件尺寸。左侧为上一版构建，右侧为本次构建。

<p align="center"><img src="docs/compare-home.png" alt="首页改版前后对比" width="920"></p>

**首页**：去掉棕色光晕与点阵底纹，改为真正的 `#000` 背景；wordmark 保留像素字体，但标签、说明、按钮和卡片全部改用无衬线正文与细线轮廓。`open image` 与 `settings` 缩到 42px 高，白色反相只留给主操作。

<p align="center"><img src="docs/compare-viewer.png" alt="查看器改版前后对比" width="920"></p>

**查看器**：标题栏从 50px 收到 42px，HUD 从 94px 收到 56px，并把文件名、规格、缩放、操作按钮排成一行。图标全部重绘为抗锯齿细线；状态只用白点、灰字和一条极细的中性色边框。

<p align="center"><img src="docs/compare-settings.png" alt="设置页改版前后对比" width="920"></p>

**设置**：保留 qView 的全部原始控件与保存/取消/应用逻辑，只替换外壳。侧栏改成 172px 的编辑式文字导航，右侧是低对比度卡片；底部按钮从大号像素块缩成 11px 正文、76px 最小宽度，主按钮为黑字白底。

<p align="center"><img src="docs/compare-about.png" alt="关于页改版前后对比" width="920"></p>

**关于**：从带光晕的纵向长页改成 720×520 的紧凑单页。左侧是 `cuq.` wordmark，右侧是细体标题与说明；三条能力说明放进 86px 高的小卡片，关闭按钮缩到 94×32。

原始前后截图分别保存在 [`docs/before/`](docs/before/) 与 [`docs/after/`](docs/after/)。

## 核心功能

- **完整保留 qView 引擎**：任意尺寸图像、动画 GIF/WebP、缩放/适应窗口/原始尺寸、拖动平移、旋转、镜像、翻转。
- **文件夹浏览**：左/右切换、顺序与倒序、循环、跳过隐藏文件、按文件名/时间/大小等排序、随机浏览。
- **文件夹幻灯片**：可配置间隔、取消与恢复；HUD 和右键菜单均可触发。
- **撤销删除**：删除的文件优先进入回收站，可在会话内撤销。
- **多窗口**：每个窗口独立浏览、缩放、旋转。
- **无障碍/配置**：完整快捷键可在设置中重绑；最近记录、背景色、标题栏行为等设置持久化到 `Cuq` 配置。
- **安静的全屏体验**：`F11` 或 `Alt+Enter` 进入/退出全屏，`Esc` 退回；全屏时鼠标静止后自动隐藏 HUD。
- **拖放即开**：把文件或本地文件从资源管理器拖进首页或查看器即可打开。
- **离线优先**：不加载网页视图、不依赖云端界面；普通查看不需要网络。

## 快捷键（默认）

| 操作 | 按键 |
| --- | --- |
| 打开文件 / 打开 URL | `Ctrl+O` / `Ctrl+Shift+O` |
| 上一张 / 下一张 | `←` / `→` |
| 第一张 / 最后一张 / 随机 | `Home` / `End` / `R` |
| 放大 / 缩小 / 重置缩放 | `Ctrl++` 或 `Ctrl+=` / `Ctrl+-` / `Ctrl+0` |
| 原始尺寸 | `O` |
| 顺时针 / 逆时针旋转 | `↑` / `↓` |
| 水平镜像 / 垂直翻转 | `F` / `Ctrl+F` |
| 进入 / 退出全屏 | `F11` 或 `Alt+Enter` / `F11`、`Alt+Enter`、`Esc` |
| 幻灯片 | 右键菜单或 HUD 播放按钮 / 设置中绑定 |
| 暂停动画 / 下一帧 | `P` / `N` |
| 显示文件信息 | `I` |
| 删除 / 永久删除 / 撤销 | `Delete` / `Shift+Delete` / `Ctrl+Z` |
| 设置 | `Ctrl+,` |
| 退出 | `Ctrl+Q` 或 `Ctrl+W` |

所有快捷键可在 **Settings → Shortcuts** 中修改；设置通过 Qt `QSettings` 持久化在 `Cuq` 应用名下。

## 下载与运行

**Windows x64 便携版**：从 [GitHub Actions](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml) 最新成功构建的 `Cuq-windows-x64` artifact 下载并解压，双击 `Cuq.exe` 即可，无需安装 Qt。

- 系统：Windows 10（1809+）/ Windows 11，x64。
- 运行时：Qt 6.8（Core / Gui / Widgets / Network / Svg）随包部署。
- 加密 HTTPS：OpenSSL 运行库由部署脚本尽力随包附带；离线看图不受影响。
- 建议解压到可写目录；不要把单独一个 `Cuq.exe` 从便携目录里拷走。

```powershell
# 从 Actions 下载 artifact 并解压后（Cuq.exe 与 Qt 运行库在同一目录）
.\Cuq.exe "D:\Pictures\some-image.png"
```

命令行可传入首个文件路径，与 qView 行为一致。右键菜单包含 qView 的全部动作；在文件上右键资源管理器也可用 "Open with" 或直接拖放。

## 设计说明：纯黑、克制、内容优先

Cuq 不是 Cue 的源码分支，也没有复制 Cue 的程序代码。参考的是它的**视觉语言**：

- **纯黑画布**：窗口、首页、设置、关于全部使用 `#000` 背景；卡片和 HUD 只在黑上抬一层（`#050505`、`#080808`、`rgba(8,8,8,232)`），不再使用渐变、光晕、点阵或暖色。
- **黑白灰的层次**：主墨色 `#f2f2f2`、次墨色 `#8a8a8a`、弱化文字 `#5c5c5c`、发丝线 `#1f1f1f` / `#252525`；需要强调时用白色反相，而不是加一种强调色。
- **两套字体各司其职**：Cue Omni 像素字只负责 `cuq.` wordmark、小号编号与少数 kicker；正文、按钮、说明、标签统一使用 Cue Clean（标题使用同一字体的 bold），并带系统字体回退以显示中文。不再把点阵字放大成整排按钮。
- **紧凑且可点**：标题栏 42px、查看器 HUD 56px 高且图标按钮 30×28、首页主按钮 300×42、关于页关闭按钮 94×32；缩小的是视觉体量，不是可点击区域。底部 HUD 的点击热区仍覆盖整条工具栏。
- **细线矢量图标**：最小化/最大化/关闭、缩放、适应、旋转、信息、播放/暂停、菜单、上一张/下一张都由 `cuqtheme.cpp` 中的抗锯齿细线重绘；悬停只做 `#171717` 的轻微抬亮，选中或主操作用白底黑字反相。
- **窗口直接拖动**：无边框标题栏按下后记录全局坐标与窗口左上角偏移，移动事件直接调用 `window()->move()`，不再依赖各平台对 `startSystemMove()` 的支持差异；首页空白区域也可按住拖动。这是对“启动后窗口无法移动”的修复。
- **让内容成为主角**：打开图片后首页让位；全屏时 HUD 静默隐藏，鼠标移动或滚轮时浮现；它仍然是查看器的边缘控件，而不是覆盖图片的大面板。
- **工程上的不同**：Cue 主打视频播放，Cuq 使用 qView 的静态图像与动画帧引擎；HUD 显示缩放、图像尺寸、文件大小、帧索引以及常用工具，而不是视频时间轴。

## 从源码构建

需要 CMake ≥ 3.16、Qt 6.4+（或 Qt 5.12+）、C++17 编译器；Windows 推荐 Qt 6.8 + MSVC 2022。

```powershell
# 配置 & 构建（Windows）
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel

# 生成可分发目录
New-Item -ItemType Directory -Force bin | Out-Null
Copy-Item build/Release/Cuq.exe bin/Cuq.exe
.\dist\scripts\download-plugins.ps1
.\dist\scripts\windeployqt.ps1
```

依赖：Qt Core / Gui / Widgets / Network / Svg；可选 LinguistTools。`.github/workflows/windows.yml` 已配置 Qt 6.8.3、MSVC、Qt 运行库与额外图像插件（TGA/AVIF 等，取决于上游插件可用性），并上传 **Cuq-windows-x64** artifact。

Linux / macOS 仍沿用 qView 的 CMake 分支，但本仓库的视觉改造与 CI 重点在 Windows；跨平台构建未作为本次交付的验收项。

### 字体与图标许可

`resources/fonts/` 中随附 Cue Omni / Cue Readable / Cue Clean 字体及各自 OFL 许可文本。Cuq 用 Cue Omni 绘制 wordmark 与小号编号，用 Cue Clean 排正文，Cue Readable 作为回退字族保留；另有 Material Icons Outlined（Apache 2.0）继续供 qView 的图标语义使用，而 Cuq 自绘的标题栏、HUD 与导航图标则是 `cuqtheme.cpp` 中的细线矢量。应用图标 `resources/cuq.png` / `dist/win/Cuq.ico` 为本项目自绘的像素品牌标。

## 与 qView 的关系

Cuq 基于 [jurplel/qView](https://github.com/jurplel/qView) 7.0 源码树（导入提交 `8652b16`）。qView 的图像核心（`QVImageCore`）、图形视图（`QVGraphicsView`）、动作/快捷键管理、配置迁移、文件删除与撤销等实现得以保留。新增的 `cuqtheme` / `cuqwidgets`、无边框标题栏、首页、HUD、关于对话框改造以及品牌重命名属于 Cuq 的修改。

原 qView 代码遵循 **GNU GPL v3**；Cuq 作为衍生作品同样以 GPLv3 分发。详见 [LICENSE](LICENSE)。上游的贡献者名单和版权归其各自作者所有。

## 设计灵感

- [qView](https://github.com/jurplel/qView) — 轻量、键盘友好的跨平台图像查看器，Cuq 的工程骨架。
- [Cue](https://github.com/tinypeep/cue) — "the video is the interface"；Cuq 的纯黑画布、克制的像素字、黑白灰层次、纤细图标与首页/HUD 组织方式均受其启发。

**Cuq 是非官方社区项目，与 jurplel、tinypeep 均无隶属关系，也未获其背书。**
