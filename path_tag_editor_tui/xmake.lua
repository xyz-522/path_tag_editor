target("path_tag_editor_tui")
    set_kind("static")
    add_deps("platform", "config", "path_object", "tui")

    add_includedirs("public/", { public = true })
    add_files("private/**.cpp")
target_end()