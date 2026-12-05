# Motrix By ImGui

使用 C++（C++23 / Win32 / DirectX 11）+ [Dear ImGui](https://github.com/ocornut/imgui) 对 [Motrix](https://github.com/agalwood/Motrix) 的非官方原生复刻，底层下载引擎切换为 [aria2-next](https://github.com/AnInsomniacy/aria2-next)（也兼容传统 `aria2c`），旨在保留 Motrix 1.0 视觉与交互体验的同时尽可能降低内存占用。

![Motrix By ImGui](docs/screenshot.png)

## 说明

- 本项目仅保证对 Motrix 原有功能的复刻与支持。
- 目前仅面向 Windows。
- 本机实测内存与性能表现（Windows 任务管理器专用工作集，仅供参考）：
  - **冷启动托盘待机**：主程序约 `3.1 MB`、`aria2-next.exe` 约 `2.0 MB`（合计约 `5.1 MB`，静止期 CPU 占用约 `0%`）
  - **前台主界面打开**：主程序约 `16.5 ~ 18.8 MB`（无锁单帧渲染耗时约 `0.21 ~ 0.24 ms`）
  - **关闭窗口缩回托盘**：自动触发 DX11 与工作集回收，主程序可压至约 `0.6 MB`（长时间后台运行回页后约 `6 MB`）

## 使用与构建

直接从 GitHub Actions / Releases 下载构建好的压缩包，将 `aria2-next.exe`（或 `aria2c.exe`）放到同级 `engine/` 目录下即可运行，也可以在程序设置里指定引擎路径或在线拉取。

如果需要自己编译（Windows + VS2022/2026 + CMake >= 4.3 + Ninja）：

```powershell
pwsh -NoProfile -File .\scripts\build.ps1 -Config Release -Test
```

## 致谢与协议

- 原版 UI 与交互设计来自 [agalwood/Motrix](https://github.com/agalwood/Motrix)（MIT）。
- 引擎与相关生态参考自 [AnInsomniacy/aria2-next](https://github.com/AnInsomniacy/aria2-next)（GPL-2.0-or-later）与 [AnInsomniacy/rayburst](https://github.com/AnInsomniacy/rayburst)（MIT）。
- 本仓库代码采用 [MIT License](LICENSE)。如果连同 `aria2-next` 二进制一起打包分发，请留意其 GPL-2.0 协议要求。
