#pragma once

#include <string>
#include <unordered_set>

namespace path_tag_editor
{

struct path_object_info
{
public:
    static constexpr std::string normal_delimiter = "_";
    static constexpr std::string section_delimiter = "__";

public:
    void set_full_base_name(const std::string& full_base_name);
    void set_base_name(const std::string& base_name);
    void set_extension(const std::string& extension);
    void set_name_section(const std::string& name_section);
    void set_tag_section(const std::string& tag_section);
    void set_tags(const std::unordered_set<std::string>& tags);
    void clear_tags();
    void add_tag(const std::string& tag);
    void remove_tag(const std::string& tag);

    const std::string& get_full_base_name() const;
    const std::string& get_base_name() const;
    const std::string& get_extension() const;
    const std::string& get_name_section() const;
    const std::string& get_tag_section() const;
    const std::unordered_set<std::string>& get_tags() const;
    bool has_tag(const std::string& tag) const;

public:
    bool operator==(const path_object_info& other) const;
    bool operator!=(const path_object_info& other) const;

protected:
    void _on_full_base_name_changed();
    void _on_base_name_changed();
    void _on_extension_changed();
    void _on_name_section_changed();
    void _on_tag_section_changed();
    void _on_tags_changed();

protected:
    void _parse_base_name_from_full_base_name();
    void _parse_extension_from_full_base_name();

    void _parse_name_section_from_base_name();
    void _parse_tag_section_from_base_name();

    void _parse_tags_from_tag_section();

protected:
    void _build_tag_section_from_tags();
    void _build_base_name_from_name_section_and_tag_section();
    void _build_full_base_name_from_base_name_and_extension();

protected:
    // the raw base name with extension
    std::string _full_base_name;

    // the base name without extension
    std::string _base_name;
    // the extension
    std::string _extension;

    // the section of base name without tag and extension
    std::string _name_section;
    // the tag section of base name without extension
    std::string _tag_section;

    // splited tags
    std::unordered_set<std::string> _tags;
};

} // namespace path_tag_editor