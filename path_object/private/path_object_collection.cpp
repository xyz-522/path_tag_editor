#include "path_object_collection.h"
#include "path_object.h"
#include <algorithm>
#include <memory>

namespace path_tag_editor
{

void path_object_collection::add_path(const std::filesystem::path& path)
{
    _path_objects.emplace(std::make_shared<path_object>(path));
}

void path_object_collection::remove(const std::shared_ptr<path_object>& path_object)
{
    _path_objects.erase(path_object);
}

void path_object_collection::clear_paths() { _path_objects.clear(); }

// ======

std::vector<std::weak_ptr<path_object>>
path_object_collection::filter_path_objects(const filter_func_type& filter_func, const sort_func_type& sort_func) const
{
    std::vector<std::weak_ptr<path_object>> filtered_path_objects;
    filtered_path_objects.reserve(_path_objects.size());

    for (const std::shared_ptr<path_object>& po : _path_objects)
    {
        if (filter_func(po))
        {
            filtered_path_objects.push_back(po);
        }
    }

    std::sort(filtered_path_objects.begin(), filtered_path_objects.end(), sort_func);

    return filtered_path_objects;
}

// ======

bool path_object_collection::has_any_dirty_path_object_editable_info() const
{
    return std::any_of(_path_objects.begin(), _path_objects.end(),
                       [](const std::shared_ptr<path_object>& po) { return po->is_editable_info_dirty(); });
}

bool path_object_collection::apply_all_path_object_editable_info(std::string* error_msg)
{
    bool result = true;

    for (const std::shared_ptr<path_object>& po : _path_objects)
    {
        result &= po->apply_editable_info(error_msg);
    }

    return result;
    ;
}

std::unordered_set<std::shared_ptr<path_object>>& path_object_collection::get_path_objects() { return _path_objects; }

} // namespace path_tag_editor