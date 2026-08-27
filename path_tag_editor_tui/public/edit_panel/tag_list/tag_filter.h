#pragma once

#include "edit_panel/edit_panel_base.h"
#include <string>

namespace path_tag_editor
{

class tag_filter : public edit_panel_base
{
public:
    tag_filter();

public:
    virtual Component build_widget() override;

public:
    virtual void update_filtered_tags();
    const std::vector<std::string>& get_filtered_tags() const;

protected:
    std::string _tags_filter_str;
    int _sort_type_index;
    int _sort_order_index;

    std::vector<std::string> _filtered_tags;
};

} // namespace path_tag_editor