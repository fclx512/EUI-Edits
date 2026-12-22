# EUI-Edits 项目协作约定

## 接手

- 先运行 `git status --short`，再读 [开发与维护规范](docs/开发流程与交接规范.md)、[文档导航](docs/目录说明.md)、[当前路线](docs/当前实现与验收路线.md)和任务相关契约，最后核对源码。
- 保留已有修改、未跟踪文件和 `out/` 证据。普通调查、实现、构建与验证直接进行；提交、推送、标签和发布须有用户明确授权。
- 对外名称为 EUI-Edits；内部保留 `neo_editor`、`NEO_EDITOR_VERSION`、`neoeditor-v*`。产品版本源是 `cmake/NeoEditorVersion.cmake`，与 EUI-NEO 框架版本分别维护。

## 实现与验证

- 编辑器入口为 `apps/neo_editor/app.cpp`，文档视图为 `apps/neo_editor/ui/editor_view.h`，输入组件与模型为 `components/input.h`、`components/input_model.h`。源字节、可见字节、视觉行与几何映射须一致；缓存键与回归范围见[渲染契约](docs/渲染后端与CPU处理契约.md)和[当前路线](docs/当前实现与验收路线.md)。
- 验证范围、GUI 交接、状态词、构建树与 `out/` 管理按开发规范执行；构建命令见[构建参数](docs/NeoEditor-发布构建说明-2026-10-02.md)，性能口径见[性能测试方法](docs/性能测试方法.md)。
- 发版按[发版流程](docs/发版流程.md)执行，统一使用 `scripts/prepare-neoeditor-release.ps1`；候选冻结与构建由一个主代理串行完成。

## 文档与收尾

- 行为、契约或命令变化时同轮更新对应文档；同步范围由 `docs/文档清单.json` 维护，新增或更名文档后先运行 `D:/Python312/python.exe scripts/check-docs.py --write-index`。
- 代码改动后运行 `D:/Python312/python.exe scripts/check-docs.py --write-review`，逐项填写 `docs/文档同步记录.json` 的结论；收尾运行 `D:/Python312/python.exe scripts/check-docs.py` 和 `git -c core.whitespace=cr-at-eol diff --check`，再用 `scripts/write-handoff-summary.ps1` 生成交接快照。检查参数与规则编号以 `check-docs.py --help` 为准。
