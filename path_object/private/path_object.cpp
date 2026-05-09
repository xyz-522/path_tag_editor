#include "path_object.h"
#include <filesystem>
#include <string>

namespace path_tag_editor
{

path_object::path_object(const std::filesystem::path& path) : _raw_path(path)
{
    _raw_info.set_full_base_name(path.filename().string());
    _editable_info = _raw_info;
}

const std::filesystem::path& path_object::get_raw_path() const { return _raw_path; }
const path_object_info& path_object::get_raw_info() const { return _raw_info; }
path_object_info& path_object::get_editable_info() { return _editable_info; }

bool path_object::is_editable_info_dirty() const { return _editable_info != _raw_info; }

bool path_object::apply_editable_info(std::string* error_msg)
{
    if (!is_editable_info_dirty())
    {
        return true;
    }

    try
    {
        const std::filesystem::path new_path = _raw_path.parent_path() / _editable_info.get_full_base_name();

        if (std::filesystem::exists(new_path) && new_path != _raw_path)
        {
            if (error_msg)
            {
                *error_msg = "path already exists.";
            }
            return false;
        }

        std::filesystem::rename(_raw_path, new_path);

        _raw_path = new_path;
        _raw_info = _editable_info;
        return true;
    }
    catch (...)
    {
        if (error_msg)
        {
            *error_msg = "unknown error.";
        }
        return false;
    }
}
} // namespace path_tag_editor