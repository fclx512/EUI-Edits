# EUI-Edits

EUI-Edits 是 Windows 记事本的轻量替代品。当前源码版本为 0.3.1，主要加入触摸屏单指操作并修复多文件打开转发；可下载版本见[发布页](https://github.com/fclx512/EUI-Edits/releases)，完整介绍与快捷键见[仓库 README](../../README.md)，改动与适用范围见[发布说明](RELEASE-NOTES.md)。

EUI-Edits is a lightweight replacement for Windows Notepad. The current source version is 0.3.1, focused on single-finger touch support and reliable multiple-file opening. See the [releases page](https://github.com/fclx512/EUI-Edits/releases) for downloads, the [repository README](../../README_EN.md) for features and shortcuts, and the [release notes](RELEASE-NOTES.md) for changes and scope.

## 使用 / Use

发行文件为单个 `EUI-Edits-<版本>-windows-x64.exe`，面向 Windows 10/11 x64，直接运行，无需安装。资源与许可嵌入程序；许可可在“设置 → 关于”查看和导出，也可运行 `EXE --export-licenses [输出路径]`。设置、会话和恢复副本保存在 `%APPDATA%\EUI-Edits\`。

Run the single `EUI-Edits-<version>-windows-x64.exe` directly on Windows 10/11 x64; no installation is needed. Resources and licenses are embedded. View or export licenses in Settings → About, or run `EXE --export-licenses [output-path]`. Settings, sessions, and recovery copies are stored in `%APPDATA%\EUI-Edits\`.

菜单或拖入均可打开文本和图片。文档库分层、分批加载目录元数据，打开文件才读取正文；聚焦条目后按 F2 重命名。图片在编辑区的独立只读标签中查看，支持切换、关闭、重排及独立视角。磁盘文件达到 512 KiB 时在后台读取；解码后的正文达到 1 MiB 时按纯文本打开。可在「设置 → 文件与系统」登记 TXT / Markdown 打开方式。触摸屏支持单指滚动、双击选词、长按拖动选字与长按松手右键菜单，不包含双指手势。从命令行或文件关联一次打开多个文件时，按顺序排队打开为标签页，不会覆盖前一个请求。

Open text or images from the menu or by dropping files into the window. The library loads directory metadata one level and one batch at a time, reading document contents when opened; press F2 on a focused entry to rename. Images open in independent read-only tabs inside the editor region, with switching, closing, reordering, and per-tab views. Files of 512 KiB or more on disk are read in the background; a decoded body of 1 MiB or more opens as plain text. Register TXT and Markdown Open with options under Settings → Files & system. On touch screens, one-finger scrolling, double-tap word selection, press-and-hold drag selection, and press-and-hold context menus are supported; two-finger gestures are not. Multiple files opened from the command line or file associations are queued in order as tabs instead of overwriting earlier requests.

## 开发 / Development

构建、验证和文档同步见[开发与维护规范](../../docs/开发流程与交接规范.md)，命令参数见[构建说明](../../docs/NeoEditor-发布构建说明-2026-10-02.md)。本目录与 CMake 目标沿用 `neo_editor` 内部标识。

See the [development and maintenance guide](../../docs/开发流程与交接规范.md) and [build parameters](../../docs/NeoEditor-发布构建说明-2026-10-02.md) (Chinese). This folder and the CMake target retain the internal `neo_editor` identifier.
