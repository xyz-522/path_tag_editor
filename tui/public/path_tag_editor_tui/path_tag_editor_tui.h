#pragma once

#include "config.h"
#include "ftxui/screen/screen.hpp"
#include "path_object.h"
#include "path_object_collection.h"
#include <memory>
namespace path_tag_editor
{

class path_tag_editor_tui
{
public:
    path_tag_editor_tui();

public:
    std::weak_ptr<path_object_collection> get_path_object_collection() const;
    void add_path(const std::filesystem::path& path);
    void start_tui();

protected:
    // void _update_path_object_filter();

    // === SHARED ===
protected:
    std::shared_ptr<config> _config = {};
    std::shared_ptr<path_object_collection> _path_object_collection = {};

protected:
    std::vector<std::string> _logs = {};

    // === LOG BUFFER ===
protected:
    static constexpr float _log_buffer__scroll_speed = 4.f;
    static constexpr int _log_buffer__height = 40;
    float _log_buffer__focus_pos_relative = 1;
    bool _log_buffer__expanded = false;
    bool _log_buffer__hovered = false;

protected: // LOG BUFFER MINI
    bool _log_buffer__mini_buffer_hovered = false;

protected: // LOG CLEAR BUTTON
    bool _log_buffer__clear_button_hovered = false;

    // === FILE LIST ===
protected:
    std::vector<std::weak_ptr<path_object>> _file_list__filtered_path_objects = {};
    std::vector<std::string> _file_list__entries = {};
    int _file_list__selected_index = 0;
    std::weak_ptr<path_object> _file_list__selected_path_object = {};
    int _file_list__split_size = 40;

protected: // FILTER
    std::string _file_list__filter_string = {};
    int _file_list__sort_toggle_a_index = 1;
    int _file_list__sort_toggle_b_index = 0;

    // === EDIT TAB ===
protected:
    static constexpr float _edit_tab__flow_scroll_speed = 2.f;
    int _edit_tab__tags_split_size = 40;
    bool _edit_tab__flow_hovered = false;
    float _edit_tab__flow_focus_pos_relative = 0;

protected: // EDIT
    std::string _edit_tab__edit_full_base_name = {};
    std::string _edit_tab__edit_base_name = {};
    std::string _edit_tab__edit_name_section = {};
    std::string _edit_tab__edit_tag_section = {};
    std::string _edit_tab__edit_extension = {};

protected: // CMD
    std::string _edit_tab__cmd_front = {};
    int _edit_tab__cmd_insert_toggle = 1;
    std::string _edit_tab__cmd_back = {};

    std::string _edit_tab__cmd_full_cmd = {};

protected: // TAGS FILTER
    std::string _edit_tab__tags_filter_str = {};
    int _edit_tab__tags_filter_sort_toggle_index_a = 1;
    int _edit_tab__tags_filter_sort_toggle_index_b = 0;

protected: // TAG EDITOR
    bool _edit_tab__tag_editor_hovered = false;

    // === FILES TAB ===
protected:
    static const int _files_tab__path_input_min_height = 10;
    std::string _files_tab__path_input_str = {};

    // === TABS ===
protected:
    int _tabs__index = 0;
};

} // namespace path_tag_editor