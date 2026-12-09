# EUI-Edits @NEO_EDITOR_VERSION@ — 发布说明

0.3.0 改善大文件打开体验和文档库操作。大文件读取不再阻塞窗口，超大正文按纯文本呈现；文档库右键可直接定位文件或复制路径。

## 中文

### 大文件打开

- 磁盘文件达到 512 KiB 时在后台线程读取；状态栏显示“正在打开 {文件名}…”，当前文档和输入保持可用。图片与更小的文本仍同步打开。
- 解码后的正文达到 1 MiB 时按纯文本呈现，不再生成语法着色和 Markdown 即时渲染；状态栏标注“大文件 · 纯文本”。正文、光标、选区、查找、替换和保存不受影响。
- 这类文档不提供折叠、标题跳转、思维导图预览和右键链接项，避免为单次操作解析整篇正文。
- 修复纯文本大文档逐行重复解析字体文件的问题。本机 Release x64 实测首次排版：4.4 MB JSON 约 0.21 秒、4.2 MB Markdown 约 0.34 秒、22 MB JSON 约 1.1 秒。首次排版仍在 UI 线程一次完成，未做分片。

### 文档库

- 条目右键菜单增加“在资源管理器中显示”和“复制文件路径 / 复制文件夹路径”，两者都会校验目标位于当前文档库内。
- 新建文件与新建文件夹的菜单文案改为“在此处新建文件 / 在此处新建文件夹”。

### 下载与更新

下载 `EUI-Edits-0.3.0-windows-x64.exe`，关闭旧程序后直接运行新 EXE。设置和恢复副本仍位于 `%APPDATA%/EUI-Edits/`。发行包为未签名的 Windows 10/11 x64 单文件；GitHub 发布页会显示资产的 SHA256 摘要。

0.3.0 后项目进入长期维护：后续版本以严重缺陷修复和可量化收益的改进为主。

本轮通过完整自动检查和候选包实窗验收；真实中文 IME、异机与多屏 DPI 场景未在本轮候选上复测。

## English

0.3.0 improves large-file opening and library actions. Large files no longer block the window while loading, very large bodies open as plain text, and the library context menu can reveal or copy paths.

### Large files

- Files of 512 KiB or more on disk are read on a background thread. The status bar names the file being opened while the current document and input stay usable. Images and smaller text files still open synchronously.
- A decoded body of 1 MiB or more is shown as plain text without syntax coloring or live Markdown rendering, and the status bar marks it "Large file · plain text". Text, caret, selection, find, replace, and saving are unaffected.
- Folding, heading navigation, mindmap preview, and link actions are unavailable in these documents so a single action never parses the whole body.
- Fixed repeated font-file resolution for each line in large plain-text layout. On this machine with Release x64, the first layout takes about 0.21 s for 4.4 MB of JSON, 0.34 s for 4.2 MB of Markdown, and 1.1 s for 22 MB of JSON. The first layout still completes once on the UI thread; it is not split.

### Library

- The entry context menu adds Show in File Explorer and Copy file path / Copy folder path; both verify that the target stays inside the current library.
- New file and new folder are labeled New file here / New folder here.

### Download and update

Download `EUI-Edits-0.3.0-windows-x64.exe`, close the old app, and run the new EXE directly. Settings and recovery copies remain in `%APPDATA%/EUI-Edits/`. The unsigned release is a single Windows 10/11 x64 executable; the GitHub release page shows the asset's SHA256 digest.

After 0.3.0, the project moves to long-term maintenance: later releases focus on critical fixes and improvements with measurable benefit.

The full automated checks and candidate GUI acceptance passed. Real Chinese IME, other machines, and mixed-DPI displays were not retested on this candidate.
