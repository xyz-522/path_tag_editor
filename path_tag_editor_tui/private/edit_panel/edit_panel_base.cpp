#include "edit_panel/edit_panel_base.h"

namespace path_tag_editor
{

void edit_panel_base::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    _file_list = file_list;
}

const std::shared_ptr<file_list>& edit_panel_base::get_file_list() const
{
    return _file_list;
}

} // namespace path_tag_editor