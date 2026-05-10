#pragma once

#include "ftxui/screen/screen.hpp"
namespace path_tag_editor
{

class path_tag_editor_tui
{
public:
    void start_tui();
    void test();

    // === SHARED ===
protected:
    std::vector<std::string> logs;

    // === LOG BUFFER ===
protected:
    static constexpr float log_buffer_scroll_speed = 4.f;
    static constexpr int log_buffer_height = 40;
    float log_buffer_focus_pos_relative = 1;
    bool log_buffer_expanded = false;
    bool log_buffer_hovered = false;

    // === LOG BUFFER MINI ===
protected:
    bool log_buffer_mini_hovered = false;
    bool log_buffer_clear_button_hovered = false;
};

} // namespace path_tag_editor