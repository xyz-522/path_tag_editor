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


void edit_panel_base::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    _log_buffer = log_buffer;
}

const std::shared_ptr<log_buffer_base>& edit_panel_base::get_log_buffer() const
{
    return _log_buffer;
}

void edit_panel_base::log_if_buffer_valid(const std::string& log)
{
    if (_log_buffer)
    {
        _log_buffer->add_log(log);
    }
}

} // namespace path_tag_editor