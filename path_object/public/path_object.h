#pragma once

#include "path_object_info.h"

#include <filesystem>

namespace path_tag_editor
{

class path_object
{
public:
    path_object(const std::filesystem::path& path);

public:
    const std::filesystem::path& get_raw_path() const;
    std::filesystem::path get_edited_path() const;
    const path_object_info& get_raw_info() const;
    path_object_info& get_editable_info();

public:
    bool is_editable_info_dirty() const;

public:
    // return true if success (also success if no change)
    bool apply_editable_info(std::string* error_msg = nullptr);

protected:
    std::filesystem::path _raw_path;
    path_object_info _raw_info;
    path_object_info _editable_info;
};

} // namespace path_tag_editor