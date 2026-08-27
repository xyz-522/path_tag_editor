#include "path_tag_editor_tui.h"

#include "ftxui/component/screen_interactive.hpp"

namespace path_tag_editor
{
_path_tag_editor_tui_::_path_tag_editor_tui_()
{
    _log_buffer_mini = std::make_shared<log_buffer_mini_with_clear_button>();
}

Component _path_tag_editor_tui_::build_widget()
{
    return _log_buffer_mini->build_widget();
}

void _path_tag_editor_tui_::start_tui()
{
    _log_buffer_mini->add_log("const std::string &log");
    _log_buffer_mini->add_log("const std::string &log132");
    _log_buffer_mini->add_log("const std::string &log465");

    ScreenInteractive screen = ScreenInteractive::Fullscreen();
    screen.Loop(build_widget());
}

} // namespace path_tag_editor