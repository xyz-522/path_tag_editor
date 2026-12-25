# Agent Guidance

This repository is a C++20 terminal application built with Xmake and FTXUI. Keep changes focused and preserve the staged-edit model: parse and edit `path_object` state first, then rename files only through an explicit apply operation.

## Repository Layout

- `main/`: executable entry point and command-line argument handling.
- `config/`: key/value configuration.
- `path_object/`: path metadata, tag parsing, and filesystem rename operations.
- `platform/`: platform-specific definitions and helpers.
- `tui/`: shared widget infrastructure and bundled FTXUI headers/libraries.
- `path_tag_editor_tui/`: application panels, file/tag lists, edit flows, logs, and user interactions.
- `utilities/`: shared C++ helpers.
- `build/` and `.xmake/`: generated artifacts; do not hand-edit or commit them.

## Public and Private Source Convention

Each module generally uses:

- `public/*.h` for exported declarations and `#include` paths.
- `private/*.cpp` for implementations.
- A module-local `xmake.lua` to declare the target and dependencies.

Do not move declarations or implementation files across modules without updating the module dependencies and include paths.

## Build Rules

- The project requires C++20.
- Xmake is the build system.
- The configured compiler toolchain is LLVM/Clang.
- Target names and source inclusion rules are defined in `xmake.lua` files.
- FTXUI is bundled for the Windows build; do not replace vendored headers or `.lib`/`.dll` files unless the dependency update is intentional and complete.

Default debug validation:

```powershell
xmake f -p windows -a x64 -m debug
xmake build
```

Build from the repository root. The expected executable is `build/windows/x64/debug/path_tag_editor.exe`.

## Code Style

- Follow `.clang-format`: 4-space indentation, Allman braces, LLVM base style, and a 120-column limit.
- Use `#pragma once` for headers.
- Place symbols in namespace `path_tag_editor`.
- Prefer existing `path_object`, `path_object_collection`, widget, and log-buffer abstractions.
- Preserve public-header and namespace compatibility unless a request explicitly changes the API.
- Keep UI strings and behavior consistent across adjacent controls.
- Avoid unrelated cleanup in the same change.

## Behavior-Critical Rules

- Filename parsing uses `_` as the normal tag delimiter and `__` as the name/tag section delimiter.
- `path_object::get_editable_info()` represents staged changes; `apply_editable_info()` performs the actual rename.
- Do not modify or delete filesystem paths unless the change explicitly requires it.
- Account for source-missing, destination-existing, and rename-failure cases.
- Keep raw path/info state separate from editable state.
- Filtered operations must only act on the filtered `path_object` set.
- Preserve weak/shared pointer ownership conventions when touching TUI selections or collections.

## Testing and Validation

There is currently no automated test suite or test target.

At minimum:

1. Build the debug target successfully.
2. Run the executable in a terminal.
3. Manually verify any changed TUI workflow.
4. For filename/tag parsing or rename changes, test with temporary non-critical files and directories in a disposable location.
5. Verify that failed renames do not silently replace or lose source files.

Do not run destructive filesystem tests in the repository root or against real user data.

## Documentation

Keep documentation synchronized:

- `README.md`: English GitHub-style documentation.
- `README.zh-CN.md`: Simplified Chinese documentation.
- `AGENTS.md`: repository guidance for coding agents.

Update README build paths or usage instructions when executable names, platforms, or build targets change.
