# Path Tag Editor

[中文文档](README.zh-CN.md)

Path Tag Editor is a terminal user interface for renaming files and folders with tags. It uses a staged editing model: changes are previewed first and are written to the filesystem only when you apply them.

## Features

- Load files or directories as command-line arguments.
- Filter and browse path objects in the TUI.
- Edit names, extensions, name sections, tag sections, and individual tags.
- Add or remove tags for the selected item or the current filter set.
- Preview the resulting name before applying changes.
- Apply, discard, or clear edits for one item, all items, or filtered items.
- Run custom commands and regex replacements from the edit panel.
- View operation logs and rename results in the interface.

## Filename Format

The editor separates a base name from its tags with `__`, and separates tags with `_`:

```text
name__tag1_tag2.ext
```

- `name` is the name section.
- `tag1_tag2` is the tag section.
- `ext` is the extension.
- The name section and tag section are edited independently in the TUI.

## Requirements

- Windows (primary supported platform)
- [Xmake](https://xmake.io/) 2.8.9 or newer
- LLVM/Clang toolchain
- C++20 support

The repository includes the FTXUI libraries used by the TUI, plus their headers under `tui/public/ftxui`.

## Build

From the repository root:

```powershell
xmake f -p windows -a x64 -m release
xmake build
```

For a debug build:

```powershell
xmake f -p windows -a x64 -m debug
xmake build
```

The executable is written to:

```text
build/windows/x64/release/path_tag_editor.exe
build/windows/x64/debug/path_tag_editor.exe
```

## Run

Open the TUI without initial paths:

```powershell
.\build\windows\x64\release\path_tag_editor.exe
```

Add files or directories as arguments:

```powershell
.\build\windows\x64\release\path_tag_editor.exe "C:\Example\photo.jpg" "C:\Example\folder"
```

Paths that do not exist are reported in the log panel instead of being loaded.

## Project Structure

```text
main/                 Executable entry point
config/               Key/value configuration implementation
path_object/          Path metadata, tag parsing, and rename operations
platform/             Platform-specific integration
tui/                  Shared widget base and bundled FTXUI
path_tag_editor_tui/  Application panels and TUI workflows
utilities/            Shared C++ utilities
build/                Generated build output
```

## Development

- Xmake targets are defined in `xmake.lua` and each module's local `xmake.lua`.
- Public headers live in `public/`; implementation files live in `private/`.
- Formatting follows `.clang-format` (LLVM-based, Allman braces, 4-space indentation).
- The project targets C++20.
- Build directories and the generated compile database are ignored by Git.

Before submitting a change:

```powershell
xmake f -p windows -a x64 -m debug
xmake build
```

There is currently no automated test suite. Changes that affect filename parsing or filesystem operations should be manually verified with non-critical sample files.

## License

This project is licensed under the GNU General Public License v3.0. See [LICENSE](LICENSE).

The bundled [FTXUI](https://github.com/ArthurSonzogni/FTXUI) library is licensed under the MIT License. See the [FTXUI repository](https://github.com/ArthurSonzogni/FTXUI), its [LICENSE file](https://github.com/ArthurSonzogni/FTXUI/blob/main/LICENSE), or the copy included at [tui/public/ftxui/FTXUI-MIT-LICENSE.txt](tui/public/ftxui/FTXUI-MIT-LICENSE.txt).
