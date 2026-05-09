#include "path_object_collection.h"
#include "path_object.h"
#include <algorithm>
#include <memory>

namespace path_tag_editor
{

void path_object_collection::add_path(const std::filesystem::path& path)
{
    _path_object_map[path] = std::make_shared<path_object>(path);
}

void path_object_collection::remove_path(const std::filesystem::path& path) { _path_object_map.erase(path); }

bool path_object_collection::path_exists(const std::filesystem::path& path) const
{
    return _path_object_map.find(path) != _path_object_map.end();
}

void path_object_collection::clear_paths() { _path_object_map.clear(); }

// ======

std::weak_ptr<path_object> path_object_collection::get_path_object(const std::filesystem::path& path) const
{
    if (path_exists(path))
    {
        return _path_object_map.at(path);
    }

    return {};
}

std::vector<std::weak_ptr<path_object>>
path_object_collection::filter_path_objects(const filter_func_type& filter_func, const sort_func_type& sort_func) const
{
    std::vector<std::weak_ptr<path_object>> filtered_path_objects;
    filtered_path_objects.reserve(_path_object_map.size());

    for (const auto& [path, path_object] : _path_object_map)
    {
        if (filter_func(path_object))
        {
            filtered_path_objects.push_back(path_object);
        }
    }

    std::sort(filtered_path_objects.begin(), filtered_path_objects.end(), sort_func);

    return filtered_path_objects;
}

// ======

bool path_object_collection::has_any_dirty_path_object_editable_info() const
{
    return std::any_of(_path_object_map.begin(), _path_object_map.end(),
                       [](const auto& pair) { return pair.second->is_editable_info_dirty(); });
}

bool path_object_collection::apply_all_path_object_editable_info(std::string* error_msg)
{
    bool result = true;

    for (auto& [path, path_object] : _path_object_map)
    {
        result &= path_object->apply_editable_info(error_msg);
    }

    return result;
    ;
}

std::unordered_map<std::filesystem::path, std::shared_ptr<path_object>>& path_object_collection::get_path_object_map()
{
    return _path_object_map;
}

} // namespace path_tag_editor