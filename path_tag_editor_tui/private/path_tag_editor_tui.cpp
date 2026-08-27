#include "path_tag_editor_tui.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"

namespace path_tag_editor
{
_path_tag_editor_tui_::_path_tag_editor_tui_()
    : _file_list_split_size(40)
    , _workspace_tab_index(0)
{
#pragma region create path object collection

    _path_object_collection = std::make_shared<path_object_collection>();

#pragma endregion


#pragma region create widgets

    _log_buffer_mini = std::make_shared<log_buffer_mini_with_clear_button>();
    _log_buffer_list = std::make_shared<log_buffer_list>();
    _file_list = std::make_shared<file_list>();
    _edit_panel = std::make_shared<edit_panel>();

#pragma endregion

#pragma region set widget properties

    _log_buffer_mini->on_log_added([this](const std::shared_ptr<log_buffer_base>&, size_t, const std::string& log)
                                   { _log_buffer_list->add_log(log); });

    _log_buffer_mini->on_log_cleared([this](const std::shared_ptr<log_buffer_base>&)
                                     { _log_buffer_list->clear_log(); });

    _log_buffer_mini->on_buffer_clicked(
        [this](const std::shared_ptr<log_buffer_mini>&)
        {
            _log_buffer_list->set_visible(!_log_buffer_list->is_visible());
            _workspace_tab_index = _log_buffer_list->is_visible() ? 1 : 0;
        });


    _file_list->set_path_object_collection(_path_object_collection);

    _edit_panel->set_file_list(_file_list);
    _edit_panel->set_log_buffer(_log_buffer_mini);

#pragma endregion
}

void _path_tag_editor_tui_::add_path(const std::filesystem::path& path)
{
    if (std::filesystem::exists(path))
    {
        _path_object_collection->add_path(path);
        _log_buffer_mini->add_log("add path: " + path.string());
    }
    else
    {
        _log_buffer_mini->add_log("add path failed: " + path.string() + ": \npath does not exist");
    }
}

Component _path_tag_editor_tui_::build_widget()
{
    Component workspace =
        ResizableSplitLeft(_file_list->build_widget(), _edit_panel->build_widget(), &_file_list_split_size);

    Component workspace_with_log_list =
        Container::Tab({workspace, _log_buffer_list->build_widget()}, &_workspace_tab_index);

    Component tui = Container::Vertical({workspace_with_log_list | flex, _log_buffer_mini->build_widget()});

    return tui;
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