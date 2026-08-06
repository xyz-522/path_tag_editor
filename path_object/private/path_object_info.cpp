#include "path_object_info.h"
#include <cstddef>
#include <filesystem>
#include <string>

namespace path_tag_editor
{

// ======
void path_object_info::set_full_base_name(const std::string& full_base_name)
{
    _full_base_name = full_base_name;
    _on_full_base_name_changed();
}

void path_object_info::set_base_name(const std::string& base_name)
{
    _base_name = base_name;
    _on_base_name_changed();
}

void path_object_info::set_extension(const std::string& extension)
{
    _extension = extension;
    _on_extension_changed();
}

void path_object_info::set_name_section(const std::string& name_section)
{
    _name_section = name_section;
    _on_name_section_changed();
}

void path_object_info::set_tag_section(const std::string& tag_section)
{
    _tag_section = tag_section;
    _on_tag_section_changed();
}

void path_object_info::set_tags(const std::unordered_set<std::string>& tags)
{
    _tags = tags;
    _on_tags_changed();
}

void path_object_info::clear_tags()
{
    _tags.clear();
    _on_tags_changed();
}

void path_object_info::add_tag(const std::string& tag)
{
    _tags.insert(tag);
    _on_tags_changed();
}

void path_object_info::remove_tag(const std::string& tag)
{
    _tags.erase(tag);
    _on_tags_changed();
}

// ======

const std::string& path_object_info::get_full_base_name() const { return _full_base_name; }
const std::string& path_object_info::get_base_name() const { return _base_name; }
const std::string& path_object_info::get_extension() const { return _extension; }
const std::string& path_object_info::get_name_section() const { return _name_section; }
const std::string& path_object_info::get_tag_section() const { return _tag_section; }
const std::unordered_set<std::string>& path_object_info::get_tags() const { return _tags; }
bool path_object_info::has_tag(const std::string& tag) const { return _tags.contains(tag); }

// ======

bool path_object_info::operator==(const path_object_info& other) const
{
    bool tag_equal = _tags.size() == other._tags.size();
    if (tag_equal)
    {
        for (const std::string& tag : _tags)
        {
            if (other._tags.find(tag) == other._tags.end())
            {
                tag_equal = false;
                break;
            }
        }
    }

    return _name_section == other._name_section && tag_equal && _extension == other._extension;
}

bool path_object_info::operator!=(const path_object_info& other) const { return !(*this == other); }

// ======

void path_object_info::_on_full_base_name_changed()
{
    // parse down 
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();

    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();

    _parse_tags_from_tag_section();
}

void path_object_info::_on_base_name_changed()
{
    // build up
    _build_full_base_name_from_base_name_and_extension();

    // parse down
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();
    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();
    _parse_tags_from_tag_section();
}

void path_object_info::_on_extension_changed()
{
    // build up
    _build_full_base_name_from_base_name_and_extension();

    // parse down
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();
    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();
    _parse_tags_from_tag_section();
}

void path_object_info::_on_name_section_changed()
{
    // build up
    _build_base_name_from_name_section_and_tag_section();
    _build_full_base_name_from_base_name_and_extension();

    // parse down
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();
    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();
    _parse_tags_from_tag_section();
}

void path_object_info::_on_tag_section_changed()
{
    // build up
    _build_base_name_from_name_section_and_tag_section();
    _build_full_base_name_from_base_name_and_extension();

    // parse down
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();
    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();
    _parse_tags_from_tag_section();
}

void path_object_info::_on_tags_changed()
{
    // build up
    _build_tag_section_from_tags();
    _build_base_name_from_name_section_and_tag_section();
    _build_full_base_name_from_base_name_and_extension();

    // parse down
    _parse_base_name_from_full_base_name();
    _parse_extension_from_full_base_name();
    _parse_name_section_from_base_name();
    _parse_tag_section_from_base_name();
    _parse_tags_from_tag_section();
}

// ======

void path_object_info::_parse_base_name_from_full_base_name()
{
    const std::filesystem::path p(_full_base_name);
    _base_name = p.stem().string();
}

void path_object_info::_parse_extension_from_full_base_name()
{
    const std::filesystem::path p(_full_base_name);
    _extension = p.extension().string();
}

void path_object_info::_parse_name_section_from_base_name()
{
    const size_t section_split_pos = _base_name.find(section_delimiter);
    if (section_split_pos != std::string::npos)
    {
        _name_section = _base_name.substr(0, section_split_pos);
    }
    else
    {
        _name_section = _base_name;
    }
}

void path_object_info::_parse_tag_section_from_base_name()
{
    const size_t section_split_pos = _base_name.find(section_delimiter);
    if (section_split_pos != std::string::npos)
    {
        _tag_section = _base_name.substr(section_split_pos + section_delimiter.length());
    }
    else
    {
        _tag_section = "";
    }
}

void path_object_info::_parse_tags_from_tag_section()
{
    _tags.clear();

    if (_tag_section.empty())
    {
        return;
    }

    std::string tag_section_to_split = _tag_section;
    size_t tag_split_pos = std::string::npos;
    do
    {
        tag_split_pos = tag_section_to_split.find(normal_delimiter);
        if (tag_split_pos != std::string::npos)
        {
            _tags.insert(tag_section_to_split.substr(0, tag_split_pos));
            tag_section_to_split = tag_section_to_split.substr(tag_split_pos + normal_delimiter.length());
            // tag_split_pos = tag_section_to_split.find(normal_delimiter);
        }
        else if (!tag_section_to_split.empty())
        {
            _tags.insert(tag_section_to_split);
        }
    } while (tag_split_pos != std::string::npos);
}

// ======

void path_object_info::_build_tag_section_from_tags()
{
    _tag_section = "";

    for (auto it = _tags.begin(); it != _tags.end(); ++it)
    {
        if (it != _tags.begin())
        {
            _tag_section += normal_delimiter;
        }

        _tag_section += *it;
    }
}

void path_object_info::_build_base_name_from_name_section_and_tag_section()
{
    if (_tag_section.empty())
    {
        _base_name = _name_section;
        return;
    }

    _base_name = _name_section + section_delimiter + _tag_section;
}

void path_object_info::_build_full_base_name_from_base_name_and_extension()
{
    _full_base_name = _base_name + _extension;
}

} // namespace path_tag_editor