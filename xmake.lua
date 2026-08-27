set_project("path_tag_editor")
set_allowedplats("windows", "linux")
set_xmakever("2.8.9")
set_languages("c++20")
add_rules("mode.debug", "mode.release")
set_toolchains("llvm", "clang")

if (is_plat("windows")) then 
add_defines("PTE_PLATFORM_WINDOWS")
elseif is_plat("macosx") then 
add_defines("PTE_PLATFORM_MACOSX")
elseif is_plat("linux") then 
add_defines("PTE_PLATFORM_LINUX")
else 
add_defines("PTE_PLATFORM_UNKNOWN")
end

-- set_runtimes("MT")
-- add_requires("ftxui", {system=false})
-- add_ldflags("/NODEFAULTLIB:MSVCP140D", {force = true})

includes("utilities", "platform", "config", "path_object", "tui", "path_tag_editor_tui", "main")