target("tui")
    set_kind("static")
    add_includedirs("public/", { public = true })
    add_files("private/**.cpp")

    add_deps("platform", "config", "path_object")

    add_linkdirs("lib/")
    add_links()
target_end()