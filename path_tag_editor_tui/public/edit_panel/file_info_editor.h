#pragma once

#include "edit_panel/edit_panel_base.h"

namespace path_tag_editor
{

class file_info_editor : public edit_panel_base
{
public:
    file_info_editor();

public:
    virtual Component build_widget() override;

protected:
    std::string _edit_full_base_name;
    std::string _edit_base_name;
    std::string _edit_name_section;
    std::string _edit_tag_section;
    std::string _edit_extension;
};

} // namespace path_tag_editor