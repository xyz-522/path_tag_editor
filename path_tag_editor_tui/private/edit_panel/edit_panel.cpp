#include "edit_panel/edit_panel.h"

#include "ftxui/component/component.hpp"


namespace path_tag_editor
{

edit_panel::edit_panel()
{
    _file_info_editor = std::make_shared<file_info_editor>();
    _edit_buttons = std::make_shared<edit_buttons>();
    _edit_cmd = std::make_shared<edit_cmd>();
    _edit_cmd_auto_run = std::make_shared<edit_cmd_auto_run>();
}

void edit_panel::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _file_info_editor->set_file_list(file_list);
    _edit_buttons->set_file_list(file_list);
    _edit_cmd->set_file_list(file_list);
    _edit_cmd_auto_run->set_file_list(file_list);
}

void edit_panel::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _file_info_editor->set_log_buffer(log_buffer);
    _edit_buttons->set_log_buffer(log_buffer);
    _edit_cmd->set_log_buffer(log_buffer);
    _edit_cmd_auto_run->set_log_buffer(log_buffer);
}

Component edit_panel::build_widget()
{
    return Container::Vertical({_file_info_editor->build_widget(), _edit_buttons->build_widget(),
                                _edit_cmd->build_widget(), _edit_cmd_auto_run->build_widget()});
}


} // namespace path_tag_editor
