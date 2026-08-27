#include "edit_panel/edit_panel.h"

namespace path_tag_editor
{

edit_panel::edit_panel()
    : _file_info_editor(std::make_shared<file_info_editor>())
{
}

void edit_panel::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _file_info_editor->set_file_list(file_list);
}

void edit_panel::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _file_info_editor->set_log_buffer(log_buffer);
}

Component edit_panel::build_widget()
{
    return _file_info_editor->build_widget();
}



}
