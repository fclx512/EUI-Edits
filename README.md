# EUI-Edits

简体中文 · [English](README_EN.md)

Windows 记事本的轻量平替项目。单个原生 EXE，免安装，打开即用；纯文本与 Markdown 即时渲染。

相较于记事本增加了侧栏文档库、基础语法着色和异常退出恢复，以及完善了多标签页的体验。以原生代码保持记事本的轻量占用：C++ / Win32 / Direct2D，无 WebView、无插件生态、知识库或 IDE 开发计划。

[下载最新版](https://github.com/fclx512/EUI-Edits/releases) · [发布说明](apps/neo_editor/RELEASE-NOTES.md) · 当前源码版本 0.3.1

## 界面预览

浅色写作界面：无边框顶栏、Markdown 工具栏与即时渲染。

![浅色主题下的 Markdown 写作界面](docs/screenshots/markdown-light.png)

深色代码界面：多标签编辑、行号与基础语法着色。

![深色主题下的代码编辑界面](docs/screenshots/code-dark.png)

主题工作台：在样张中查看配色，用起始色生成素净、柔和或鲜明的方案。

![主题工作台与本地自动配色](docs/screenshots/theme-workbench.png)

应用图标与 Markdown、文本、代码、数据及其他文件的文档图标：

![应用图标（上）与五类文档图标（下）](docs/screenshots/icons-overview.png)

## 主要功能

- **Markdown 即时渲染**：标题、列表、引用、代码块、表格、任务项和本地图片直接呈现在文稿中，当前行显示源码。
- **日常文本编辑**：多标签、侧栏文档库、查找替换（可限定选区）、行号、自动换行、基础语法着色；图片可在独立只读标签中查看；从命令行或文件关联一次打开多个文件时按顺序排队打开。
- **写作辅助**：大纲、折叠、打字机/专注模式、Wiki 链接与跨文件标题跳转。
- **触摸屏**：单指拖动滚动正文并带惯性，双击选词，长按拖动选字、长按松手打开右键菜单；不包含双指手势。
- **可靠保存**：保留编码、BOM 和换行类型；检查外部修改；异常退出后恢复为独立草稿。
- **大文件**：磁盘文件达到 512 KiB 时在后台读取，状态栏显示正在打开的文件名，窗口保持可交互；解码后的正文达到 1 MiB 时按纯文本呈现，不再做语法着色和 Markdown 即时渲染。首次排版仍在 UI 线程完成。
- **外观**：明暗主题、字体与缩放、圆角/直角；可选的主题工作台（实验性）支持 JSON/CSS 导入与编辑。

## 资源占用

原生 Win32 / Direct2D，无 WebView；界面按需刷新，文档库只扫描元数据，不一次载入目录中的全部正文。

以下为整体工作集参考（当前源码 Release x64 实测，2026-12-09，Windows 11、125% DPI、1280×800 客户区，闲置 10 秒）：

| 场景 | 整体工作集 |
| --- | ---: |
| 空白文档，1 个标签 | 51.4 MiB |
| 3 个小 Markdown 标签，合计 2,580 字节 | 62.6 MiB |
| 9 MiB 纯文本，73,728 行 | 97.2 MiB |
| 9 MiB Markdown，同等行数（按纯文本呈现） | 131.7 MiB |

9 MiB Markdown 的正文超过 1 MiB，按纯文本呈现；旧版即时渲染时约 278.7 MiB。实际占用随版本、系统、设置和文档变化；复测口径见[性能测试方法](docs/性能测试方法.md)。

## Markdown

| 语法 | 显示方式 |
| --- | --- |
| 标题（`#` 与下划线式）、段落 | 即时渲染，原位编辑 |
| 粗体、斜体、行内代码、删除线、下划线 | 渲染为对应样式 |
| 链接、Wiki 链接 | 可点击跳转 |
| 有序 / 无序列表、任务列表、引用 | 渲染列表与引用；任务项可勾选 |
| 围栏代码、表格、分隔线、frontmatter | 渲染对应块 |
| 本地图片（独占一行） | 显示图片，可点击预览 |
| 行内数学 `$...$` | 按代码样式呈现 |
| HTML | 保留源码，不执行 |
| 高亮、注释、脚注、callout 等扩展 | 无专门样式，源码保持可编辑 |
| 公式排版、远程图片 | 不支持 |

## 下载与使用

从[发布页](https://github.com/fclx512/EUI-Edits/releases)下载 `EUI-Edits-<版本>-windows-x64.exe`，双击运行，无需安装或解压资源。目标平台为 Windows 10/11 x64，目前未签名。

设置、会话和恢复副本位于 `%APPDATA%\EUI-Edits\`，不随 EXE 移动。可在「设置 → 文件与系统」登记 TXT / Markdown 打开方式。恢复副本定期写入，不是逐次自动保存，重要内容仍应主动保存。启动后会检查正式版更新，可在设置中关闭；不会自动下载或安装。

## 常用操作

| 操作 | 快捷键 |
| --- | --- |
| 新建 / 打开 | `Ctrl+N` / `Ctrl+O` |
| 保存 / 另存为 | `Ctrl+S` / `Ctrl+Shift+S` |
| 关闭标签 | `Ctrl+W` |
| 查找 / 替换 | `Ctrl+F` / `Ctrl+H` |
| 下一 / 上一标签 | `Ctrl+Tab` / `Ctrl+Shift+Tab` |
| 设置 | `Ctrl+,` |

## 范围

- 单文件默认上限 64 MiB；拒绝二进制或无法可靠解码的文件。
- 支持 UTF-8、UTF-16 LE/BE 和 Windows ANSI；保存保留编码、BOM、LF/CRLF。
- 不做知识库、插件、代码补全、编译调试、云同步；复杂排版交给外部文档软件。

## 开发

构建需要 Windows、Visual Studio 2022/2026 或 Build Tools（C++ 桌面开发 + Windows SDK）、CMake、PowerShell 7 和 Python 3；第三方依赖源码随仓库提供。

```powershell
pwsh -NoProfile -File ./scripts/check-neoeditor.ps1
pwsh -NoProfile -File ./scripts/package-neoeditor.ps1
```

输出为 `out/euiedits-<版本>-single-exe/EUI-Edits-<版本>-windows-x64.exe`。源码目录、CMake 目标与脚本名称保留 `neo_editor` 内部标识。完整检查与参数见[开发与维护规范](docs/开发流程与交接规范.md)和[构建说明](docs/NeoEditor-发布构建说明-2026-10-02.md)，文档入口见[导航](docs/目录说明.md)。

## 许可

基于 [EUI-NEO](https://github.com/sudoevolve/EUI-NEO) 开发，遵循 [Apache-2.0](LICENSE)。第三方库与字体处理的许可见[第三方说明](apps/neo_editor/THIRD-PARTY-NOTICES.md)及 [LICENSES](apps/neo_editor/LICENSES)；完整文本嵌入 EXE，可在「设置 → 关于」查看。
