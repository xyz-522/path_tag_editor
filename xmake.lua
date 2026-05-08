set_project("path_tag_editor")
set_allowedplats("windows", "linux")
set_xmakever("2.8.9")
set_languages("c++20")
add_rules("mode.debug", "mode.release")

includes("config", "path_object", "tui", "main")