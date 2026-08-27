#include "log_buffer/log_buffer_list.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/component/mouse.hpp"

#include <algorithm>


namespace path_tag_editor
{
log_buffer_list::log_buffer_list()
    : _is_visible(false)
    , _is_hovered(false)
    , _scroll_speed(5.f)
    , _focus_pos_relative(0.0f)
{
}

Component log_buffer_list::build_widget()
{
    Component log_buffer_list = Renderer(
        [this]()
        {
            Elements log_text_elements;
            int log_index = 0;
            for (const std::string& log_str : _logs)
            {
                log_text_elements.emplace_back(paragraph(std::to_string(log_index) + " | " + log_str) | xflex);
                ++log_index;
            }

            return vbox(log_text_elements) | xflex;
        });

    Component log_buffer_list_scroll = Renderer(log_buffer_list,
                                                [this, log_buffer_list]()
                                                {
                                                    return log_buffer_list->Render() |
                                                           focusPositionRelative(0, get_focus_pos_relative()) |
                                                           vscroll_indicator | yframe | borderHeavy | xflex | yflex;                                                         
                                                });

    Component log_buffer_list_scroll_hoverable = Hoverable(log_buffer_list_scroll,
                                                           [this, log_buffer_list_scroll](bool hovered)
                                                           {
                                                               _is_hovered = hovered;
                                                               if (hovered)
                                                               {
                                                                   log_buffer_list_scroll->TakeFocus();
                                                               }
                                                           });

    Component log_buffer_list_scroll_interactive = CatchEvent(
        log_buffer_list_scroll_hoverable,
        [this, log_buffer_list_scroll_hoverable](Event event)
        {
            if (!is_hovered() && is_visible())
            {
                return false;
            }

            if (event.is_mouse() && event.mouse().motion == Mouse::Motion::Pressed)
            {
                if (event.mouse().button == Mouse::WheelUp)
                {
                    set_focus_pos_relative(std::clamp(get_focus_pos_relative() -
                                                          (1.f / static_cast<float>(_logs.size()) * get_scroll_speed()),
                                                      0.f, 1.f));
                }
                else if (event.mouse().button == Mouse::WheelDown)
                {
                    set_focus_pos_relative(std::clamp(get_focus_pos_relative() +
                                                          (1.f / static_cast<float>(_logs.size()) * get_scroll_speed()),
                                                      0.f, 1.f));
                }
                return true;
            }

            return false;
        });

    Component log_buffer_list_scroll_interactive_with_filler =
        Container::Vertical({Renderer([]() { return filler(); }), log_buffer_list_scroll_interactive | clear_under});

    Component log_buffer_list_scroll_interactive_with_filler_maybe =
        Maybe(log_buffer_list_scroll_interactive_with_filler, [this]() { return is_visible(); });

    return log_buffer_list_scroll_interactive_with_filler_maybe;
}


bool log_buffer_list::is_visible() const
{
    return _is_visible;
}

void log_buffer_list::set_visible(bool visible)
{
    _is_visible = visible;
}


bool log_buffer_list::is_hovered() const
{
    return _is_hovered;
}


void log_buffer_list::set_scroll_speed(float scroll_speed)
{
    _scroll_speed = scroll_speed;
}


float log_buffer_list::get_scroll_speed() const
{
    return _scroll_speed;
}


float log_buffer_list::get_focus_pos_relative() const
{
    return _focus_pos_relative;
}

void log_buffer_list::set_focus_pos_relative(float focus_pos_relative)
{
    _focus_pos_relative = focus_pos_relative;
}


} // namespace path_tag_editor