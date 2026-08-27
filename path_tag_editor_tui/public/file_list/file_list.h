#pragma once

#include "file_list/file_filter.h"
#include "path_object.h"
#include <memory>
#include <string>
#include <vector>

namespace path_tag_editor
{

class file_list : public file_filter
{
public:
    file_list();

public:
    virtual Component build_widget() override;

public:
    std::vector<std::string> get_file_list_entries() const;
    int get_selected_file_index() const;
    std::weak_ptr<path_object> get_selected_path_object() const;

public:
    void select_next();
    void select_previous();

protected:
    std::vector<std::string> _file_list_entries;
    int _selected_file_index;
    std::weak_ptr<path_object> _selected_path_object;
};

} // namespace path_tag_editor