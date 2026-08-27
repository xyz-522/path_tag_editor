#pragma once

#include "file_list/file_list.h"
#include "log_buffer/log_buffer_base.h"
#include "widget/widget.h"
#include <memory>


namespace path_tag_editor
{

class edit_panel_base : public widget
{
public:
    virtual void set_file_list(const std::shared_ptr<file_list>& file_list);
    const std::shared_ptr<file_list>& get_file_list() const;

    virtual void set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer);
    const std::shared_ptr<log_buffer_base>& get_log_buffer() const;
    void log_if_buffer_valid(const std::string& log);

protected:
    std::shared_ptr<file_list> _file_list;
    std::shared_ptr<log_buffer_base> _log_buffer;
};

} // namespace path_tag_editor