#include "edit_panel/edit_flow/edit_flow.h"

#include "ftxui/component/component.hpp"

namespace path_tag_editor
{

edit_flow::edit_flow()
{
    _file_info_editor = std::make_shared<edit_info>();
    _edit_buttons = std::make_shared<edit_buttons>();
    _edit_cmd = std::make_shared<edit_cmd>();
    _edit_cmd_auto_run = std::make_shared<edit_cmd_auto_run>();
    _edit_file = std::make_shared<edit_file>();
}

void edit_flow::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _file_info_editor->set_file_list(file_list);
    _edit_buttons->set_file_list(file_list);
    _edit_cmd->set_file_list(file_list);
    _edit_cmd_auto_run->set_file_list(file_list);
    _edit_file->set_file_list(file_list);
}

void edit_flow::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _file_info_editor->set_log_buffer(log_buffer);
    _edit_buttons->set_log_buffer(log_buffer);
    _edit_cmd->set_log_buffer(log_buffer);
    _edit_cmd_auto_run->set_log_buffer(log_buffer);
    _edit_file->set_log_buffer(log_buffer);
}

Component edit_flow::build_widget()
{
    return Container::Vertical({_file_info_editor->build_widget(), _edit_buttons->build_widget(),
                                _edit_cmd->build_widget(), _edit_cmd_auto_run->build_widget(),
                                _edit_file->build_widget()});
}

} // namespace path_tag_editor