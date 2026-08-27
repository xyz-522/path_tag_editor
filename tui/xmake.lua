target("tui")
    set_kind("static")

    add_includedirs("public/", { public = true })

    add_files("private/**.cpp")

    add_deps("utilities", "platform", "config", "path_object")

    -- add_defines("FTXUI_SHARED") 
    -- add_packages("ftxui")
    add_linkdirs("lib/", { public = true })
    add_links("ftxui-component", "ftxui-dom", "ftxui-screen")

    after_build(function (target)
        os.cp("$(scriptdir)/lib/ftxui-component.dll", target:targetdir())
        os.cp("$(scriptdir)/lib/ftxui-screen.dll", target:targetdir())
        os.cp("$(scriptdir)/lib/ftxui-dom.dll", target:targetdir())
    end) 

target_end()