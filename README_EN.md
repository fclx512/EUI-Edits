# EUI-Edits

[简体中文](README.md) · English

A lightweight replacement for Windows Notepad. One native EXE, no installation, ready to type; plain text and Markdown with live rendering.

Compared with Notepad, it adds a sidebar library, basic syntax coloring, and crash recovery, and it improves the multi-tab experience. Native code keeps the footprint light: C++ / Win32 / Direct2D, no WebView, no plugin ecosystem, and no plans for a knowledge base or IDE.

[Download latest](https://github.com/fclx512/EUI-Edits/releases) · [Release notes](apps/neo_editor/RELEASE-NOTES.md) · Current source version 0.3.1

## Interface preview

Light writing view: a borderless top bar, Markdown tools, and live rendering.

![Markdown writing interface in the light theme](docs/screenshots/markdown-light.png)

Dark code view: multiple tabs, line numbers, and basic syntax coloring.

![Code editing interface in the dark theme](docs/screenshots/code-dark.png)

Theme workspace: preview colors on a sample and generate neutral, soft, or vivid palettes from a seed color.

![Theme workspace and local palette generation](docs/screenshots/theme-workbench.png)

Application icon and document icons for Markdown, text, code, data, and other files:

![Application icon (top) and the five document icons (bottom)](docs/screenshots/icons-overview.png)

## Main features

- **Live Markdown rendering**: Headings, lists, blockquotes, code blocks, tables, tasks, and local images appear directly in the document; the current line shows its source.
- **Everyday text editing**: Multiple tabs, a sidebar library, find and replace (optionally scoped to a selection), line numbers, word wrap, and basic syntax coloring; images open in separate read-only tabs; multiple files opened from the command line or file associations are queued in order.
- **Writing aids**: Outline, folding, typewriter/focus modes, and wiki links with cross-file heading navigation.
- **Touch screen**: One-finger drag scrolls the document with inertia, double-tap selects a word, and press-and-hold drags a selection or opens the context menu on release; two-finger gestures are not included.
- **Reliable saving**: Preserves encoding, BOM, and line endings; checks for external changes; restores unsaved work as separate drafts after an abnormal exit.
- **Large files**: Files of 512 KiB or more on disk are read in the background; the status bar names the file being opened and the window stays responsive. A decoded body of 1 MiB or more is shown as plain text without syntax coloring or live Markdown rendering. The first layout still runs on the UI thread.
- **Appearance**: Light/dark themes, fonts and scaling, rounded/square corners; an optional experimental theme workspace supports JSON/CSS import and editing.

## Resource use

Native Win32 / Direct2D, no WebView; the interface redraws on demand, and the library scans metadata without loading all document bodies at once.

Idle working-set reference (current source, Release x64, 2026-12-09; Windows 11, 125% DPI, 1280×800 client area, after 10 seconds idle):

| Scenario | Total working set |
| --- | ---: |
| Empty document, one tab | 51.4 MiB |
| Three small Markdown tabs, 2,580 bytes total | 62.6 MiB |
| 9 MiB plain text, 73,728 lines | 97.2 MiB |
| 9 MiB Markdown, same line count (shown as plain text) | 131.7 MiB |

A 9 MiB Markdown body exceeds the 1 MiB threshold and is shown as plain text; the previous live-rendering build used about 278.7 MiB. Actual use varies with version, system, settings, and document; see the [performance measurement guide](docs/性能测试方法.md) for the procedure.

## Markdown

| Syntax | Display |
| --- | --- |
| Headings (`#` and setext), paragraphs | Rendered in place, edited in place |
| Bold, italic, inline code, strikethrough, underline | Rendered with the matching style |
| Links, wiki links | Clickable |
| Ordered/unordered lists, task lists, blockquotes | Lists and quotes rendered; tasks can be checked |
| Fenced code, tables, dividers, frontmatter | Rendered as blocks |
| Local images on their own line | Image shown; click to preview |
| Inline math `$...$` | Shown in code style |
| HTML | Source kept, not executed |
| Highlights, comments, footnotes, callouts | No dedicated styling; source stays editable |
| Formula typesetting, remote images | Not supported |

## Download and use

Download `EUI-Edits-<version>-windows-x64.exe` from the [releases page](https://github.com/fclx512/EUI-Edits/releases) and run it directly; no installation or resource extraction is needed. The target platform is Windows 10/11 x64, and the build is currently unsigned.

Settings, sessions, and recovery copies live in `%APPDATA%\EUI-Edits\` and do not move with the EXE. You can register TXT and Markdown Open with options under Settings → Files & system. Recovery copies are written periodically, not on every keystroke; save important work yourself. The app checks for stable updates after launch; checks can be disabled in Settings, and updates are never downloaded or installed automatically.

## Common actions

| Action | Shortcut |
| --- | --- |
| New / open | `Ctrl+N` / `Ctrl+O` |
| Save / Save As | `Ctrl+S` / `Ctrl+Shift+S` |
| Close tab | `Ctrl+W` |
| Find / replace | `Ctrl+F` / `Ctrl+H` |
| Next / previous tab | `Ctrl+Tab` / `Ctrl+Shift+Tab` |
| Settings | `Ctrl+,` |

## Scope

- Default file limit: 64 MiB; binary files and files that cannot be decoded reliably are rejected.
- Supports UTF-8, UTF-16 LE/BE, and Windows ANSI; saving preserves encoding, BOM, and LF/CRLF.
- No knowledge base, plugins, code completion, build/debug tools, or cloud sync; use an external document editor for complex typesetting.

## Development

Building requires Windows, Visual Studio 2022/2026 or Build Tools (C++ desktop workload and Windows SDK), CMake, PowerShell 7, and Python 3; third-party dependency sources are included in the repository.

```powershell
pwsh -NoProfile -File ./scripts/check-neoeditor.ps1
pwsh -NoProfile -File ./scripts/package-neoeditor.ps1
```

The output is `out/euiedits-<version>-single-exe/EUI-Edits-<version>-windows-x64.exe`. Source folders, CMake targets, and script names retain the internal `neo_editor` identifier. See the [development and maintenance guide](docs/开发流程与交接规范.md) and [build guide](docs/NeoEditor-发布构建说明-2026-10-02.md) for checks and parameters, and the [documentation index](docs/目录说明.md) for other topics (Chinese).

## License

EUI-Edits is built on [EUI-NEO](https://github.com/sudoevolve/EUI-NEO) under the [Apache-2.0 license](LICENSE). Third-party library and font-processing licenses are in the [third-party notices](apps/neo_editor/THIRD-PARTY-NOTICES.md) and [LICENSES](apps/neo_editor/LICENSES); the complete texts are embedded in the EXE and available under Settings → About.
