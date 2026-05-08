target("main")
    set_kind("binary")
    add_files("*.cpp")

    add_deps("platform", "config", "path_object", "tui")
target_end()