#pragma once

#include "edit_panel/edit_panel_base.h"

#include "edit_panel/edit_flow/edit_flow.h"
#include "tag_list/tag_list.h"

#include <memory>

namespace path_tag_editor
{

class edit_panel : public edit_panel_base
{
public:
    edit_panel();

public:
    virtual void set_file_list(const std::shared_ptr<file_list>& file_list) override;
    virtual void set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer) override;

public:
    virtual Component build_widget() override;

protected:
    std::shared_ptr<edit_flow> _edit_flow;
    std::shared_ptr<tag_list> _tag_list;
    int _tag_list_split_size;
};

}