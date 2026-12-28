<div align="center">

<h1>cuq<span style="color:#ffb066">.</span></h1>

**the image is the interface.**

一个把 [qView](https://github.com/jurplel/qView) 的图像引擎，重新做成 [Cue](https://github.com/tinypeep/cue) 式像素极简界面的 Windows 图片查看器。

[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-ffb066?style=flat-square)](LICENSE)
[![Windows x64](https://img.shields.io/badge/platform-Windows%20x64-E6E0D5?style=flat-square)](https://github.com/ZerooTTwo/Cuq/actions)
[![Build](https://img.shields.io/github/actions/workflow/status/ZerooTTwo/Cuq/windows.yml?branch=main&style=flat-square&label=build)](https://github.com/ZerooTTwo/Cuq/actions/workflows/windows.yml)

<img src="docs/cuq-home.png" alt="Cuq 首页" width="880">

</div>

---

## 关于 Cuq

Cuq 是 **qView 7.0 的社区衍生版**，不是换皮或简单改名的压缩包。它在保留 qView 的图像解码、缩放、旋转、动画、文件浏览、配置和安全模型的基础上，重做了整个外层体验，让它更接近 Cue 的气质：**像素字、黑色画布、暖琥珀色点缀、克制的控件**。

> "the image is the interface." 图像就是界面。  
> 所以 Cuq 尽量把界面让给图片本身。

## 界面一览

|  | |
| --- | --- |
| <img src="docs/cuq-home.png" width="420" alt="首页：像素品牌字、拖放区和最近打开"> | <img src="docs/cuq-viewer.png" width="420" alt="查看器：无边框标题栏、图像画布和底部浮动 HUD"> |
| **首页** — 像素品牌字、暖色光晕、点阵底纹、拖放区、本地最近历史。 | **查看器** — 50px 吸顶自绘标题栏，图像居中，88px 圆角浮动 HUD。 |
| **全屏** — 图像铺满画面，HUD 静默隐藏，移动鼠标或滚轮时浮现，2.2 秒无操作后自动隐藏。 | **设置与关于** — 统一深色 QSS，暖色焦点；全量字体随安装包离线分发。 |

<p align="center"><img src="docs/cuq-fullscreen.png" alt="Cuq 全屏查看：图像铺满画面，底部仅保留一条 HUD" width="880"></p>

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

## 设计说明：我们如何参考 Cue

Cuq 不是 Cue 的源码分支，也没有复制 Cue 的程序代码。参考的是它的**视觉语言**：

- **像素字与等宽节奏**：品牌字 `cuq.` 与按钮、快捷键提示采用 Cue Omni（OFL 许可）；正文分别使用 Cue Readable / Cue Clean（OFL 许可）。
- **黑场与暖光**：背景 `#060606`、表面 `#0d0d0c`、琥珀强调 `#ffb066`，细线 `#2a2723`；很低的对比层次。
- **让内容成为主角**：标题栏和 HUD 都是薄而安静的边缘控件；打开图片后首页让位，全屏时 HUD 让位。
- **有手感的交互**：像素图标使用 9×9 点阵自绘，悬停与选中以暖色点亮；首页、HUD、重开均可键鼠操作。
- **工程上的不同**：Cue 主打视频播放，Cuq 使用 qView 的静态图像与动画帧引擎；我们的 HUD 显示缩放、图像尺寸、帧数、索引以及常用工具，而不是视频时间轴。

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

`resources/fonts/` 中随附 Cue Omni / Cue Readable / Cue Clean 字体及各自 OFL 许可文本；另有 Material Icons Outlined（Apache 2.0）供 qView 控件图标语义使用。应用图标 `resources/cuq.png` / `dist/win/Cuq.ico` 为本项目自绘的像素品牌标。

## 与 qView 的关系

Cuq 基于 [jurplel/qView](https://github.com/jurplel/qView) 7.0 源码树（导入提交 `8652b16`）。qView 的图像核心（`QVImageCore`）、图形视图（`QVGraphicsView`）、动作/快捷键管理、配置迁移、文件删除与撤销等实现得以保留。新增的 `cuqtheme` / `cuqwidgets`、无边框标题栏、首页、HUD、关于对话框改造以及品牌重命名属于 Cuq 的修改。

原 qView 代码遵循 **GNU GPL v3**；Cuq 作为衍生作品同样以 GPLv3 分发。详见 [LICENSE](LICENSE)。上游的贡献者名单和版权归其各自作者所有。

## 设计灵感

- [qView](https://github.com/jurplel/qView) — 轻量、键盘友好的跨平台图像查看器，Cuq 的工程骨架。
- [Cue](https://github.com/tinypeep/cue) — "the video is the interface"；Cuq 的像素排版、暖色黑场、标题栏/HUD/首页组织方式的灵感来源。

**Cuq 是非官方社区项目，与 jurplel、tinypeep 均无隶属关系，也未获其背书。**
