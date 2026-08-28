#pragma once

#include "edit_panel/edit_panel_base.h"

namespace path_tag_editor
{

class edit_file : public edit_panel_base
{
public:
    edit_file();

public:
    virtual Component build_widget() override;

protected:
    std::string _path_input_str;
    std::string _regex_cache;
    std::string _regex_input_string;
    std::string _replacement_string;
    bool _regex_case_sensitive;
};

} // namespace path_tag_editor