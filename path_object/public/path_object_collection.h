#pragma once

#include "path_object.h"
#include <cstddef>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace path_tag_editor
{

class path_object_collection
{
public:
    using filter_func_type = std::function<bool(const std::shared_ptr<path_object>&)>;
    using sort_func_type =
        std::function<bool(const std::weak_ptr<path_object>&, const std::weak_ptr<path_object>&)>;

public:
    void add_path(const std::filesystem::path& path);
    void remove(const std::shared_ptr<path_object>& path_object);
    void clear_paths();

public:
    std::vector<std::weak_ptr<path_object>> filter_path_objects(
        const filter_func_type& filter_func = [](const std::shared_ptr<path_object>&) { return true; },
        const sort_func_type& sort_func = [](const std::weak_ptr<path_object>&, const std::weak_ptr<path_object>&)
        { return true; }) const;

public:
    bool has_any_dirty_path_object_editable_info() const;
    bool apply_all_path_object_editable_info(std::string* error_msg);

public:
    std::unordered_map<std::string, size_t> get_relevance_for_tag(const std::string& tag) const;
    std::unordered_map<std::string, size_t> get_relevance_for_tags(const std::unordered_set<std::string>& tags) const;

public:
    std::unordered_set<std::shared_ptr<path_object>>& get_path_objects();

protected:
    std::unordered_set<std::shared_ptr<path_object>> _path_objects;
};

} // namespace path_tag_editor