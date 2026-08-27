target("main")
    set_kind("binary")
    add_files("*.cpp")

    add_deps("platform", "config", "path_object", "tui", "path_tag_editor_tui")
target_end()