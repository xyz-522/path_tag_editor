# Path Tag Editor

[English](README.md)

Path Tag Editor 是一个用于通过标签重命名文件和文件夹的终端用户界面（TUI）。编辑采用暂存模式：先预览修改，确认应用后才会写入文件系统。

## 功能

- 可通过命令行参数加载文件或目录。
- 在 TUI 中筛选和浏览路径对象。
- 编辑名称、扩展名、名称段、标签段和单个标签。
- 为选中项或当前筛选结果批量增删标签。
- 在应用前预览重命名结果。
- 对单个、全部或筛选出的项目执行应用、撤销和清除操作。
- 在编辑面板中运行自定义命令并执行正则替换。
- 在界面中查看操作日志和重命名结果。

## 文件名格式

编辑器使用 `__` 分隔基础名称与标签，并使用 `_` 分隔多个标签：

```text
名称__标签1_标签2.扩展名
```

- `名称` 是名称段。
- `标签1_标签2` 是标签段。
- `扩展名` 是文件扩展名。
- 名称段和标签段可以在 TUI 中独立编辑。

## 环境要求

- Windows（主要支持平台）
- [Xmake](https://xmake.io/) 2.8.9 或更高版本
- LLVM/Clang 工具链
- 支持 C++20 的编译器

仓库已包含 TUI 所需的 FTXUI 库及 `tui/public/ftxui` 下的头文件。

## 构建

在仓库根目录执行：

```powershell
xmake f -p windows -a x64 -m release
xmake build
```

调试构建：

```powershell
xmake f -p windows -a x64 -m debug
xmake build
```

可执行文件位置：

```text
build/windows/x64/release/path_tag_editor.exe
build/windows/x64/debug/path_tag_editor.exe
```

## 运行

不传入初始路径直接打开 TUI：

```powershell
.\build\windows\x64\release\path_tag_editor.exe
```

通过参数添加文件或目录：

```powershell
.\build\windows\x64\release\path_tag_editor.exe "C:\Example\photo.jpg" "C:\Example\folder"
```

不存在的路径会写入日志面板，不会加载到列表中。

## 项目结构

```text
main/                 可执行程序入口
config/               键值配置实现
path_object/          路径元数据、标签解析和重命名操作
platform/             平台相关集成
tui/                  通用控件基类和随仓库提供的 FTXUI
path_tag_editor_tui/  应用面板与 TUI 工作流
utilities/            通用 C++ 工具
build/                自动生成的构建产物
```

## 开发

- Xmake 目标定义在根目录 `xmake.lua`及各模块的本地 `xmake.lua` 中。
- 公共头文件位于 `public/`；实现文件位于 `private/`。
- 格式遵循 `.clang-format`（基于 LLVM、Allman 大括号、4 空格缩进）。
- 项目使用 C++20。
- 构建目录和自动生成的编译数据库已由 Git 忽略。

提交修改前建议执行：

```powershell
xmake f -p windows -a x64 -m debug
xmake build
```

当前仓库没有自动化测试套件。涉及文件名解析或文件系统操作的修改，应使用无关紧要的测试文件进行手工验证。

## 许可证

本项目采用 GNU General Public License v3.0。详见 [LICENSE](LICENSE)。

仓库中包含的 [FTXUI](https://github.com/ArthurSonzogni/FTXUI) 库采用 MIT 许可证。请参阅 [FTXUI 仓库](https://github.com/ArthurSonzogni/FTXUI)、其 [LICENSE 文件](https://github.com/ArthurSonzogni/FTXUI/blob/main/LICENSE)，或仓库内的许可证副本 [tui/public/ftxui/FTXUI-MIT-LICENSE.txt](tui/public/ftxui/FTXUI-MIT-LICENSE.txt)。
