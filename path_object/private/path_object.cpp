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
std::filesystem::path path_object::get_edited_path() const
{
    return _raw_path.parent_path() / _editable_info.get_full_base_name();
}
const path_object_info& path_object::get_raw_info() const { return _raw_info; }
path_object_info& path_object::get_editable_info() { return _editable_info; }

bool path_object::is_editable_info_dirty() const { return _editable_info != _raw_info; }

bool path_object::apply_editable_info(std::string* error_msg)
{
    if (!is_editable_info_dirty())
    {
        return true;
    }

    const std::filesystem::path new_path = _raw_path.parent_path() / _editable_info.get_full_base_name();
    try
    {

        if (!std::filesystem::exists(_raw_path))
        {
            if (error_msg)
            {
                *error_msg += "rename failed: " + _raw_path.string() + " to " + new_path.string() +
                              ": raw path not exist: " + _raw_path.string() + "\n";
            }
            return false;
        }

        if (std::filesystem::exists(new_path) && new_path != _raw_path)
        {
            if (error_msg)
            {
                *error_msg += "rename failed: " + _raw_path.string() + " to " + new_path.string() +
                              ": path already exists: " + new_path.string() + "\n";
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
            *error_msg += "rename failed: " + _raw_path.string() + " to " + new_path.string() + ": unknown error.\n";
        }
        return false;
    }
}
} // namespace path_tag_editor