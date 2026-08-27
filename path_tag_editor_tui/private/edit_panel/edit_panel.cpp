#include "edit_panel/edit_panel.h"

#include "ftxui/component/component.hpp"


namespace path_tag_editor
{

edit_panel::edit_panel()
{
    _edit_flow = std::make_shared<edit_flow>();
}

void edit_panel::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _edit_flow->set_file_list(file_list);
}

void edit_panel::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _edit_flow->set_log_buffer(log_buffer);
}

Component edit_panel::build_widget()
{
    return _edit_flow->build_widget();
}


} // namespace path_tag_editor
