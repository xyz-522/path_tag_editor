#pragma once

#include "edit_panel/edit_panel_base.h"

#include "edit_panel/edit_flow/edit_info.h"
#include "edit_panel/edit_flow/edit_buttons.h"
#include "edit_panel/edit_flow/edit_cmd.h"
#include "edit_panel/edit_flow/edit_cmd_auto_run.h"
#include "edit_file.h"

#include <memory>

namespace path_tag_editor
{

class edit_flow : public edit_panel_base
{
public:
    edit_flow();

public:
    virtual void set_file_list(const std::shared_ptr<file_list>& file_list) override;
    virtual void set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer) override;

public:
    virtual Component build_widget() override;

protected:
    std::shared_ptr<edit_info> _file_info_editor;
    std::shared_ptr<edit_buttons> _edit_buttons;
    std::shared_ptr<edit_cmd> _edit_cmd;
    std::shared_ptr<edit_cmd_auto_run> _edit_cmd_auto_run;
    std::shared_ptr<edit_file> _edit_file;

protected:
    bool _edit_flow_hovered;
    float _edit_flow_scroll_speed;
    float _edit_flow_focus_pos_relative;
};

} // namespace path_tag_editor