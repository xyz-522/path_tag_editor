#pragma once

#include "edit_panel/edit_panel_base.h"

namespace path_tag_editor
{

class edit_buttons : public edit_panel_base
{
public:
    virtual Component build_widget() override;
};

} // namespace path_tag_editor