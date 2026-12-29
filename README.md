<div align="center">

<h1>cuq<span style="color:#f2f2f2">.</span></h1>

**the image is the interface.**

一个把 [qView](https://github.com/jurplel/qView) 的图像引擎，重新做成 [Cue](https://github.com/tinypeep/cue) 式纯黑像素界面的中文 Windows 图片查看器。

[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-f2f2f2?style=flat-square)](LICENSE)
[![Windows x64](https://img.shields.io/badge/platform-Windows%20x64-2b2b2b?style=flat-square)](https://github.com/ZerooTTwo/Cuq/actions)
[![Build](https://img.shields.io/github/actions/workflow/status/ZerooTTwo/Cuq/windows.yml?branch=main&style=flat-square&label=build)](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml)

<img src="docs/cuq-home.png" alt="Cuq 首页" width="880">

</div>

---

## 关于 Cuq

Cuq 是 **qView 7.0 的社区衍生版**，不是换皮或简单改名的压缩包。它在保留 qView 的图像解码、缩放、旋转、动画、文件浏览、配置和安全模型的基础上，重做了整个外层体验，并直接采用 [Cue](https://github.com/tinypeep/cue) 的真实字体与原始字节图标：**纯黑画布、黑白灰的墨色层次、Cue Omni + Fusion Pixel 10px 中文像素排版、安静的无边框首页操作与紧凑 HUD**。它提供中文 Windows 安装程序，可在安装时勾选登记图片关联，之后将 Cuq 确认为默认图片查看器，就能直接接管双击图片的打开请求。

> "the image is the interface." 图像就是界面。  
> 所以 Cuq 尽量把界面让给图片本身。

## 界面一览

|  | |
| --- | --- |
| <img src="docs/cuq-home.png" width="420" alt="首页：黑底白色 cuq. wordmark、Cue 式图标按钮与最近打开列表"> | <img src="docs/cuq-viewer.png" width="420" alt="查看器：中文像素标题栏、图像画布和底部单行 HUD"> |
| **首页** — 纯黑画布、Cue Omni wordmark、带真实 open-folder / gear 图标的安静文字按钮、最近打开列表。没有营销标签或装饰小字。 | **查看器** — 无边框标题栏，底部单行圆角 HUD 自动隐去，鼠标移到底部或按 `H` 时呼出。 |
| **全屏** — 图像铺满画面，HUD 同样默认自动隐藏；移到窗口底部、按 `H` 或使用右键菜单可随时呼出。 | **设置与关于** — 同一套中文像素字体、纯黑卡片、方形控件与反相悬停；设置中新增「图片关联」。 |

<p align="center"><img src="docs/cuq-fullscreen.png" alt="Cuq 全屏查看：图像铺满画面，底部 HUD 随鼠标移动浮现" width="880"></p>

普通窗口同样安静：停止操作 2.2 秒后底部工具栏自动隐藏，只留下图像；把鼠标移到底部、按 `H` 或使用右键菜单即可重新呼出。

<p align="center"><img src="docs/cuq-viewer-clean.png" alt="Cuq 查看器：底部 HUD 自动隐藏后只保留中文像素标题栏和图像" width="880"></p>

## 改版前后对比

本轮把上一版的细线矢量图标与英文界面，升级为 Cue 的真实字体与原始图标、中文界面和 Windows 图片关联。左侧是最初的纯黑矢量构建，右侧是采用 Cue 资源的当前构建；两版保留同一套 qView 图像操作逻辑。

<p align="center"><img src="docs/compare-home.png" alt="首页改版前后对比" width="920"></p>

**首页**：保留 `#000` 纯黑画布与 Cue Omni wordmark，删除「免费 / 开源 / Windows」营销标签、冗余状态小字与装饰性边框。打开图片与设置均改为 Cue 式的安静图标按钮：真实 `cue:open-file` 文件夹和 `gear` 位图配中文标签，悬停时只出现低对比度底色；最近为空时也只保留一行「这里还没有内容」。

<p align="center"><img src="docs/compare-viewer.png" alt="查看器改版前后对比" width="920"></p>

**查看器**：图像解码、缩放与浏览方式不变。标题栏副标题为「图像查看器」，HUD 的文件规格为中文，`fit` 按钮及其状态明确写作「适合窗口」；上一张、下一张、缩小、放大、适合窗口、旋转、信息、播放与更多按钮使用 Cue 的 `prev-file`、`next-file`、`minus`、`plus`、`fs-enter`、`reset`、`cue:info`、`play/pause`、`dots` 原始位图，逐格绘制而不抗锯齿。

<p align="center"><img src="docs/compare-settings.png" alt="设置页改版前后对比" width="920"></p>

**设置**：保留 qView 的全部原始控件与保存/取消/应用逻辑。分类、页面标题、说明、底部按钮全部为中文；按钮字使用 Cue 的 Fusion Pixel 10px 中文像素字形，输入框、下拉框、复选框、单选按钮与按钮统一为黑底方角硬边。侧栏新增第 5 项「图片关联」，用于登记、撤销并打开 Windows 默认应用设置。

<p align="center"><img src="docs/compare-about.png" alt="关于页改版前后对比" width="920"></p>

**关于**：纯黑横向版面为中文排版：左侧 Cue Omni `cuq.` wordmark，右侧「安放每一帧的安静角落。」；下方是版本、三条能力卡片、上游署名以及「本地 / 离线」状态，关闭按钮使用中文像素字。

原始截图分别保存在 [`docs/vector/`](docs/vector/)（最初的纯黑矢量英文版）与 [`docs/after/`](docs/after/)（当前 Cue 原生字体与图标版）。更早的暖色试验版归档在 [`docs/history/`](docs/history/)。

## Windows 安装包

<p align="center"><img src="docs/cuq-installer.png" alt="Cuq 中文安装向导：欢迎页与选择附加任务页，可勾选关联常见图片文件（用 Cuq 打开）" width="920"></p>

发布产物为 **`Cuq-Setup-x64-1.0.1.exe`**，面向 Windows 10（1809+）/ Windows 11 x64。安装程序由 Inno Setup 构建，向导、任务说明、开始菜单项与卸载器均为简体中文：

1. 运行 `Cuq-Setup-x64-1.0.1.exe`。安装为**当前用户**安装，无需管理员权限；默认目录为 `%LOCALAPPDATA%\Programs\Cuq`，也可以自行更改。可在文件属性→详细信息中确认产品版本为 `1.0.1`。
2. 在 **选择附加任务** 页面确认已勾选 **「关联常见图片文件（用 Cuq 打开）」**。这是安装时唯一的可选项，默认勾选；不想要文件关联时取消勾选即可。
3. 安装器会把完整的便携运行时（`Cuq.exe`、Qt 6.8 DLL、平台与图像格式插件）部署到安装目录。勾选关联时，会调用 `Cuq.exe --register-image-app` 在当前用户下登记「用 Cuq 打开」、右键菜单和 Windows 图片应用能力。
4. 安装完成后可直接启动 Cuq；之后可随时在 **设置 → 05 图片关联** 中补做关联、撤销接管，或点击 **打开默认应用** 在 Windows 设置里把 Cuq 选为默认图片查看器。
5. 卸载可在 Windows「设置 → 应用」或开始菜单的 **卸载 Cuq** 中完成。卸载器会调用 `Cuq.exe --unregister-image-app` 移除 Cuq 的关联与右键登记，并保留用户自己的 Cuq 设置与最近记录文件夹（如仍存在）。

安装向导的附加任务页会同时提示：**勾选后可以在图片的「打开方式」中选择 Cuq；Windows 仍会由用户在「默认应用」中确认默认图片查看器。** 这与应用内「接管图片打开」是同一套显式注册机制，不会静默篡改 Windows 的 `UserChoice`。

> 安装包未做代码签名。若 Windows SmartScreen 首次运行时提示未知发布者，请核对校验值后选择「更多信息 → 仍要运行」。原始的便携 zip 仍然保留，安装版与便携版共享同一套图像引擎和界面。

## 接管 Windows 图片打开请求

<p align="center"><img src="docs/cuq-association.png" alt="设置 → 05 图片关联：登记为图片打开方式并打开 Windows 默认应用" width="760"></p>

Cuq 不是只能手工拖入图片的查看器。打开 **设置 → 05 图片关联**，点击 **接管图片打开**：

1. Cuq 会为当前已部署的图像插件实际支持的图片格式（如 JPG、PNG、GIF、BMP、WebP、TIFF、ICO、SVG 等）登记「用 Cuq 打开」。格式列表来自运行时实际可解码的 `QImageReader::supportedImageFormats()`，不登记当前不能解码的类型。
2. 登记写入 **当前用户**（`HKCU`），不需要管理员权限：`Software\Cuq\Capabilities`、`RegisteredApplications`、`Software\Classes\Cuq.Image`、`Applications\Cuq.exe`、对应图片扩展名的 `OpenWithProgids`，以及资源管理器右键的「用 Cuq 打开」。它不会删除其它查看器的菜单项，也不会触碰受保护的 `UserChoice` 键。
3. 随后自动打开 Windows 的 **默认应用** 设置，并带上 Cuq 的注册提示。Windows 10/11 要求由你本人在系统设置中选择 **Cuq** 或 **Cuq 图片** 作为默认图片查看器；Cuq 不会也不能静默替换默认程序。确认后，双击资源管理器里的图片就会启动 Cuq。
4. 已有一个 Cuq 查看器在运行时，Windows 再次送来的文件路径会通过本地用户专属通信转发给现有窗口并加载新图片，不会堆出一排重复的 Cuq 进程。
5. **撤销接管** 会移除 Cuq 登记的 ProgID、应用能力、右键菜单与 OpenWithProgids 条目。移动便携文件夹后，原登记路径会失效，设置页会提示「需要重新接管」，重新点击即可。

也可以在命令行无界面登记或撤销：

```powershell
.\Cuq.exe --register-image-app
.\Cuq.exe --unregister-image-app
```

> 说明：右键「用 Cuq 打开」由 `SystemFileAssociations\<扩展名>\shell\Cuq` 提供；默认程序必须由用户在 Windows 默认应用设置中确认。这是 Windows 的设计约束，不是缺少实现。

## 核心功能

- **完整保留 qView 引擎**：任意尺寸图像、动画 GIF/WebP、缩放/适应窗口/原始尺寸、拖动平移、旋转、镜像、翻转。
- **文件夹浏览**：左/右切换、顺序与倒序、循环、跳过隐藏文件、按文件名/时间/大小等排序、随机浏览。
- **文件夹幻灯片**：可配置间隔、取消与恢复；HUD 和右键菜单均可触发。
- **撤销删除**：删除的文件优先进入回收站，可在会话内撤销。
- **多窗口**：每个窗口独立浏览、缩放、旋转。
- **无障碍/配置**：完整快捷键可在设置中重绑；最近记录、背景色、标题栏行为等设置持久化到 `Cuq` 配置。
- **安静的无遮挡查看**：普通窗口与全屏下，HUD 在无操作 2.2 秒后自动隐藏；把鼠标移到窗口底部即可重新呼出，移入 HUD 时会保持可见，按 `H` 或右键菜单可立即隐藏/显示。`F11` 或 `Alt+Enter` 进入/退出全屏，`Esc` 退回。
- **拖放即开**：把文件或本地文件从资源管理器拖进首页或查看器即可打开。
- **离线优先**：不加载网页视图、不依赖云端界面；普通查看不需要网络。
- **接管系统打开请求**：登记为每用户图片应用；命令行传入的文件、Explorer「打开方式」及用户设为默认后的双击，都会进入 Cuq。单实例检查支持把新路径转交给已有窗口。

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
| 显示 / 隐藏底部工具栏 | `H` 或右键菜单 |
| 暂停动画 / 下一帧 | `P` / `N` |
| 显示文件信息 | `I` |
| 删除 / 永久删除 / 撤销 | `Delete` / `Shift+Delete` / `Ctrl+Z` |
| 设置 | `Ctrl+,` |
| 退出 | `Ctrl+Q` 或 `Ctrl+W` |

所有快捷键可在 **设置 → 快捷键** 中修改；设置通过 Qt `QSettings` 持久化在 `Cuq` 应用名下。

## 下载与运行

**Windows x64 安装版（推荐）**：从 [GitHub Actions](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml) 最新成功构建的 `Cuq-Setup-x64-1.0.1` artifact 下载安装程序并运行；安装时可按需勾选图片文件关联。

**Windows x64 便携版**：从 [GitHub Actions](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml) 最新成功构建的 `Cuq-windows-x64` artifact 下载并解压，双击 `Cuq.exe` 即可，无需安装 Qt。

- 系统：Windows 10（1809+）/ Windows 11，x64。
- 运行时：Qt 6.8（Core / Gui / Widgets / Network / Svg）随包部署。
- 加密 HTTPS：OpenSSL 运行库由部署脚本尽力随包附带；离线看图不受影响。
- 建议解压到可写目录；不要把单独一个 `Cuq.exe` 从便携目录里拷走。

```powershell
# 从 Actions 下载 artifact 并解压后（Cuq.exe 与 Qt 运行库在同一目录）
.\Cuq.exe "D:\Pictures\some-image.png"
```

命令行可传入首个文件路径，与 qView 行为一致。右键菜单包含 qView 的全部动作；资源管理器中的「打开方式」、右键「用 Cuq 打开」或直接拖放也都可以打开图片。

## 设计说明：纯黑、克制、内容优先

Cuq 不是 Cue 的源码分支，也没有复制 Cue 的程序代码。参考的是它的**视觉语言**：

- **纯黑画布**：窗口、首页、设置、关于全部使用 `#000` 背景；卡片和 HUD 只在黑上抬一层（`#050505`、`#080808`、`rgba(8,8,8,232)`），不再使用渐变、光晕、点阵或暖色。
- **黑白灰的层次**：主墨色 `#f2f2f2`、次墨色 `#8a8a8a`、弱化文字 `#5c5c5c`、发丝线 `#1f1f1f` / `#252525`；需要强调时用白色反相，而不是加一种强调色。
- **使用 Cue 真正的两套字**：Cue Omni 负责 `cuq.` wordmark 与英文短标签；中文界面使用 Cue 自己采用的 Fusion Pixel 10px Proportional `zh_hans`（从 Cue 的 `third_party/fusion-pixel-font/` WOFF 转为 TTF 后内嵌于 qrc）。Cue Clean 用于西文正文，Cue Readable 作为回退保留。中文字体随 exe 内嵌，不依赖系统安装。
- **紧凑且可点**：标题栏 42px、查看器 HUD 56px 高、首页两个操作区分别为 300×56 与 150×56；首页按钮没有永久边框和营销式色块，悬停仅用 `#181818` 底色提亮。
- **原始像素图标**：`cuqtheme.cpp` 中保存了 tinypeep/cue 的 `src/icons.json` 和 `src/ui/action_icons.inc` 原始点阵，包括 `win-min`、`win-max`、`x-small`、`open`、`gear`、`chev`、`prev-file`、`next-file`、`plus`、`minus`、`fs-enter`、`reset`、`play`、`pause`、`dots`、`cue:open-file` 与 `cue:info`。绘制时按整个 art pixel 放大，不做矢量重画和抗锯齿；设置与关于的关闭钮同样使用中文像素字与方角边界。
- **窗口直接拖动**：无边框标题栏按下后记录全局坐标与窗口左上角偏移，移动事件直接调用 `window()->move()`，不再依赖各平台对 `startSystemMove()` 的支持差异；首页空白区域也可按住拖动。这是对“启动后窗口无法移动”的修复。
- **让内容成为主角**：打开图片后首页让位；普通模式和全屏下 HUD 都会自动隐去，只有把鼠标移到底部、按 `H` 或从右键菜单选择「显示底部工具栏」时才出现；它仍然是查看器的边缘控件，而不是长期覆盖图片的大面板。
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

安装程序需要额外安装 [Inno Setup 6](https://jrsoftware.org/isinfo.php)（CI 使用 6.7.1）。在已经部署好运行时的目录（默认 `bin`）之后，可用 `ISCC.exe` 编译 `installer/Cuq.iss`：

```powershell
ISCC.exe /Qp /DSourceDir="D:\path\to\Cuq\bin" /DAppVersion=1.0.1 installer\Cuq.iss
# 输出：installer\output\Cuq-Setup-x64-1.0.1.exe
```

CI 在构建安装器后还会做两轮真实静默安装测试：

- `/TASKS=associate`：验证应用文件、卸载器、`Cuq.Image`、`RegisteredApplications`、扩展名 `OpenWithProgids` 与右键命令已登记；卸载后验证上述关联被移除。
- `/TASKS=""`：验证用户取消关联时不会写入 Cuq 的关联注册表项，且仍能安装、启动与卸载。

`ChineseSimplified.isl` 来自 [Inno Setup 官方翻译仓库](https://github.com/jrsoftware/issrc/tree/main/Files/Languages/Unofficial)，并保留 UTF-8 BOM 以兼容 Inno Setup 6 的脚本与语言文件解析。

Linux / macOS 仍沿用 qView 的 CMake 分支，但本仓库的视觉改造与 CI 重点在 Windows；跨平台构建未作为本次交付的验收项。

### 字体与图标许可

`resources/fonts/` 中随附 Cue Omni / Cue Readable / Cue Clean 字体及各自 OFL 文本，以及 Fusion Pixel 10px Proportional `zh_hans` 与 Cue 仓库随附的 `FusionPixel-OFL.txt`（SIL Open Font License 1.1）。这些字体来自 [tinypeep/cue](https://github.com/tinypeep/cue) 的 `assets/fonts` 与 `third_party/fusion-pixel-font`；Cuq 仅将 WOFF 解包为 TTF 并随应用分发。另有 Material Icons Outlined（Apache 2.0）继续供 qView 原有菜单的图标语义使用。标题栏、首页、HUD 与导航像素位图按 Cue 项目（GPL-3.0-or-later）的原始矩阵引入并在 `cuqtheme.cpp` 注释中注明来源；qView 衍生部分与这些 Cue 素材均按 GPLv3 兼容条款分发。应用图标 `resources/cuq.png` / `dist/win/Cuq.ico` 为本项目自绘的像素品牌标。

## 与 qView 的关系

Cuq 基于 [jurplel/qView](https://github.com/jurplel/qView) 7.0 源码树（导入提交 `8652b16`）。qView 的图像核心（`QVImageCore`）、图形视图（`QVGraphicsView`）、动作/快捷键管理、配置迁移、文件删除与撤销等实现得以保留。新增的 `cuqtheme` / `cuqwidgets`、无边框标题栏、首页、HUD、关于对话框、Windows 图片关联以及品牌重命名属于 Cuq 的修改。Cuq 不是 tinypeep/cue 的代码分支，界面层的字体、点阵图标与控件组织方式直接参考并部分复用了 Cue 的 GPL-3.0-or-later 素材与设计，Cue 的版权归其作者所有。

原 qView 代码遵循 **GNU GPL v3**；Cuq 作为衍生作品同样以 GPLv3 分发。详见 [LICENSE](LICENSE)。上游的贡献者名单和版权归其各自作者所有。

## 设计灵感

- [qView](https://github.com/jurplel/qView) — 轻量、键盘友好的跨平台图像查看器，Cuq 的工程骨架。
- [Cue](https://github.com/tinypeep/cue) — "the video is the interface"；Cuq 的纯黑画布、Cue Omni + Fusion Pixel 10px 像素排版、原始点阵按钮与首页/HUD 组织方式来自该项目。

**Cuq 是非官方社区项目，与 jurplel、tinypeep 均无隶属关系，也未获其背书。**
