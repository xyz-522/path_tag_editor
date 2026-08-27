target("utilities")
    set_kind("static")

    add_includedirs("public/", { public = true })
    add_files("private/**.cpp")

target_end()