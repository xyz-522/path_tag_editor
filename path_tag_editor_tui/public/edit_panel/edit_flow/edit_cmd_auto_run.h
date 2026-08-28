#pragma once

#include "edit_panel/edit_panel_base.h"
#include "path_object.h"
#include <string>

namespace path_tag_editor
{

class edit_cmd_auto_run : public edit_panel_base
{
public:
    edit_cmd_auto_run();

public:
    virtual Component build_widget() override;

public:
    const std::string& get_front_cmd() const;
    void set_front_cmd(const std::string& cmd);

    const std::string& get_back_cmd() const;
    void set_back_cmd(const std::string& cmd);

    const std::string& get_full_cmd() const;

public:
    void update_cmd();

protected:
    std::string _cmd_front;
    int _cmd_insert_type_toggle;
    std::string _cmd_back;

    std::string _cmd_full;

    bool _auto_run_on_selected_changed;
    bool _auto_run_only_on_valid_selection;

protected:
    std::weak_ptr<path_object> _last_selected_path_object;
};

} // namespace path_tag_editor