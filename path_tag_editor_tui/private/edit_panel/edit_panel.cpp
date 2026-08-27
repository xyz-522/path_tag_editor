#include "edit_panel/edit_panel.h"

#include "ftxui/component/component.hpp"


namespace path_tag_editor
{

edit_panel::edit_panel()
    : _tag_list_split_size(40)
{
    _edit_flow = std::make_shared<edit_flow>();
    _tag_list = std::make_shared<tag_list>();
}

void edit_panel::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _edit_flow->set_file_list(file_list);
    _tag_list->set_file_list(file_list);
}

void edit_panel::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _edit_flow->set_log_buffer(log_buffer);
    _tag_list->set_log_buffer(log_buffer);
}

Component edit_panel::build_widget()
{
    return ResizableSplitRight(_tag_list->build_widget(), _edit_flow->build_widget(), &_tag_list_split_size);
}


} // namespace path_tag_editor
