#pragma once

#include "edit_panel/tag_list/tag_filter.h"

namespace path_tag_editor
{

class tag_list : public tag_filter
{
public:
    tag_list();

public:
    virtual Component build_widget() override;

protected:
    bool _tag_list_hovered;
};

} // namespace path_tag_editor