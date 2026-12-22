# EUI-Edits @NEO_EDITOR_VERSION@ — 发布说明

0.3.1 加入触摸屏单指操作支持，并修复多文件打开时请求可能互相覆盖的问题。

## 中文

### 触摸屏

- 编辑区支持单指触摸：点按定位或操作，拖动滚动正文并带惯性，双击选词且可拖动扩展，长按拖动选字、长按松手打开右键菜单；不包含双指手势。
- 手势判定、像素滚动、选词和输入队列由自动测试覆盖。本机无触摸屏，真机点按、惯性、长按菜单、滚动条和触摸键盘尚未实机验收（NOT_RUN）。

### 多文件与打开方式

- 命令行、文件关联或“打开方式”以及二次启动转发支持一次传入多个文件，分别排队打开为独立标签页，不再由后一个请求覆盖前一个。
- 后台读取或模态确认期间保留待打开队列，结束后按顺序继续；上下文、保存和恢复行为不变。

### 下载与更新

下载 `EUI-Edits-0.3.1-windows-x64.exe`，关闭旧程序后直接运行新 EXE。设置和恢复副本仍位于 `%APPDATA%/EUI-Edits/`。发行包为未签名的 Windows 10/11 x64 单文件；GitHub 发布页会显示资产的 SHA256 摘要。

本轮通过完整自动检查；真实触摸屏、真实中文 IME、异机与多屏 DPI 场景未在本轮候选上验收。

## English

0.3.1 adds single-finger touch support and fixes multiple-file open requests overwriting each other.

### Touch screen

- The editor region supports single-finger touch: tap to place the caret or activate a control, drag to scroll the document with inertia, double-tap to select a word and drag to extend it, and press-and-hold to drag out a selection or open the context menu on release. Two-finger gestures are not included.
- Gesture decisions, pixel scrolling, word selection, and the input queue are covered by automated tests. This machine has no touch screen; tap, inertia, long-press menus, scrollbars, and the touch keyboard have not yet been accepted on real hardware (NOT_RUN).

### Multiple files and Open with

- Command-line arguments, file associations or Open with, and second-instance forwarding now accept multiple files at once and queue each as its own tab instead of letting a later request overwrite an earlier one.
- The pending queue stays intact during background reads and modal confirmations, then resumes in order. Context, save, and recovery behavior are unchanged.

### Download and update

Download `EUI-Edits-0.3.1-windows-x64.exe`, close the old app, and run the new EXE directly. Settings and recovery copies remain in `%APPDATA%/EUI-Edits/`. The unsigned release is a single Windows 10/11 x64 executable; the GitHub release page shows the asset's SHA256 digest.

The full automated checks passed on this candidate; real touch hardware, real Chinese IME, other machines, and mixed-DPI displays were not accepted on this candidate.
