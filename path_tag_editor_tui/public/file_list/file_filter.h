#pragma once

#include "path_object.h"
#include "path_object_collection.h"
#include "widget/widget.h"
#include <memory>

namespace path_tag_editor
{

class file_filter : public widget
{
public:
    using delegate_on_filter_update = std::function<void(const std::shared_ptr<file_filter>&)>;

public:
    file_filter();

public:
    virtual Component build_widget() override;

public:
    void set_path_object_collection(const std::shared_ptr<path_object_collection>& path_object_collection);
    const std::shared_ptr<path_object_collection>& get_path_object_collection() const;

    const std::vector<std::weak_ptr<path_object>>& get_filtered_path_objects() const;

    void set_filter_string(const std::string& filter_string);
    const std::string& get_filter_string() const;

    void set_sort_type_index(int sort_type_index);
    int get_sort_type_index() const;

    void set_sort_order_index(int sort_order_index);
    int get_sort_order_index() const;

public:
    virtual void update_filtered_path_objects();
    void on_filter_update(const delegate_on_filter_update& delegate);

protected:
    std::shared_ptr<path_object_collection> _path_object_collection;
    std::vector<std::weak_ptr<path_object>> _filtered_path_objects;

    std::string _filter_string;
    int _sort_type_index;
    int _sort_order_index;

    delegate_on_filter_update _on_filter_update;
};

} // namespace path_tag_editor