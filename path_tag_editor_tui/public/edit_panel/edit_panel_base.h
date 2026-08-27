#pragma once

#include "file_list/file_list.h"
#include "widget/widget.h"
#include <memory>


namespace path_tag_editor
{

class edit_panel_base : public widget
{
public:
    virtual void set_file_list(const std::shared_ptr<file_list>& file_list);
    const std::shared_ptr<file_list>& get_file_list() const;

protected:
    std::shared_ptr<file_list> _file_list;
};

} // namespace path_tag_editor