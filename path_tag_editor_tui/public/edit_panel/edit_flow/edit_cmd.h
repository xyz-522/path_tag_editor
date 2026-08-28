#pragma once

#include "edit_panel/edit_panel_base.h"
#include <string>

namespace path_tag_editor
{

class edit_cmd : public edit_panel_base
{
public:
    edit_cmd();

public:
    virtual Component build_widget() override;

public:
    const std::string& get_front_cmd() const;
    void set_front_cmd(const std::string& cmd);

    const std::string& get_back_cmd() const;
    void set_back_cmd(const std::string& cmd);

    const std::string& get_full_cmd() const;
    const std::string& get_cmd_display() const;

protected:
    std::string _cmd_front;
    int _cmd_insert_filter_toggle;
    int _cmd_insert_dirty_toggle;
    int _cmd_insert_type_toggle;
    std::string _cmd_back;

    std::string _cmd_full;
    std::string _cmd_display;
};

} // namespace path_tag_editor