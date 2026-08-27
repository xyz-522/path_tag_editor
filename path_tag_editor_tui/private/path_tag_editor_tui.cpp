#include "path_tag_editor_tui.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"

namespace path_tag_editor
{
_path_tag_editor_tui_::_path_tag_editor_tui_()
{
#pragma region create widgets

    _log_buffer_mini = std::make_shared<log_buffer_mini_with_clear_button>();
    _log_buffer_list = std::make_shared<log_buffer_list>();

#pragma endregion

#pragma region bind delegates

    _log_buffer_mini->on_log_added([this](const std::shared_ptr<log_buffer_base>&, size_t, const std::string& log)
                                   { _log_buffer_list->add_log(log); });

    _log_buffer_mini->on_log_cleared([this](const std::shared_ptr<log_buffer_base>&)
                                     { _log_buffer_list->clear_log(); });

    _log_buffer_mini->on_buffer_clicked([this](const std::shared_ptr<log_buffer_mini>&)
                                        { _log_buffer_list->set_visible(!_log_buffer_list->is_visible()); });

#pragma endregion
}

Component _path_tag_editor_tui_::build_widget()
{


    return Container::Vertical({_log_buffer_list->build_widget(), _log_buffer_mini->build_widget()});
}

void _path_tag_editor_tui_::start_tui()
{
    for (int i = 0; i < 100; i++)
    {
        _log_buffer_mini->add_log("const std::string &log");
        _log_buffer_mini->add_log("const std::string &log132");
        _log_buffer_mini->add_log("const std::string &log465");
    }

    ScreenInteractive screen = ScreenInteractive::Fullscreen();
    screen.Loop(build_widget());
}

} // namespace path_tag_editor