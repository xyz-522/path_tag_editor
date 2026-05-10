#include "path_tag_editor_tui/path_tag_editor_tui.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/mouse.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/util/ref.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace path_tag_editor
{

void path_tag_editor_tui::test()
{
    using namespace ftxui;

    auto screen = ScreenInteractive::Fullscreen();
    screen.TrackMouse(true); // 关键：接收鼠标事件，否则滚轮无效

    // 1. 准备内容
    Elements lines;
    for (int i = 0; i < 100; ++i)
    {
        lines.push_back(text("Line " + std::to_string(i + 1)));
    }
    auto content = vbox(lines);

    // 2. 创建滚动组件（双参数Renderer）
    auto scroll_component = Renderer([&] { return content; });

    float y = 0.5;

    // 4. 最终渲染器
    auto final_renderer = Renderer(
        scroll_component,
        [&] { return scroll_component->Render() | focusPositionRelative(0, y) | vscroll_indicator | yframe | border; });

    //     auto ttt = CatchEvent(final_renderer, [](Event event) {

    // });

    // 6. 启动主循环
    screen.Loop(final_renderer);
}

void path_tag_editor_tui::start_tui()
{
    using namespace ftxui;

    _config = std::make_shared<config>();
    _path_object_collection = std::make_shared<path_object_collection>();

    _path_object_collection->add_path("./123.jpg");
    _path_object_collection->add_path("./234.jpg");
    _path_object_collection->add_path("./345.jpg");
    _path_object_collection->add_path("./456.jpg");
    _path_object_collection->add_path("./567.jpg");

    _filtered_path_objects = _path_object_collection->filter_path_objects();

    _file_list_entries.clear();
    for (const std::weak_ptr<path_object>& po : _filtered_path_objects)
    {
        if (po.expired())
        {
            _file_list_entries.emplace_back("INVALID");
            continue;
        }

        _file_list_entries.emplace_back(po.lock()->get_raw_info().get_full_base_name());
    }

    _logs.emplace_back("Valty &&Val...1");
    _logs.emplace_back("Valty &&Val...2");
    _logs.emplace_back("Valty &&Val...3");
    _logs.emplace_back("Valty &&Val...4");
    _logs.emplace_back("Valty &&Val...5");
    _logs.emplace_back("Valty &&Val...6");
    _logs.emplace_back("Valty &&Val...7");
    _logs.emplace_back("Valty &&Val...8");
    _logs.emplace_back("Valty &&Val...asd");
    _logs.emplace_back("Valty &&Val...asdddd");
    _logs.emplace_back("Valty &&Val...wwqewqeq");
    _logs.emplace_back("Valty &&Val...cxvxcv");
    _logs.emplace_back("Valty &&Val...1");
    _logs.emplace_back("Valty &&Val...2");
    _logs.emplace_back("Valty &&Val...3");
    _logs.emplace_back("Valty &&Val...4");
    _logs.emplace_back("Valty &&Val...5");
    _logs.emplace_back("Valty &&Val...6");
    _logs.emplace_back("Valty &&Val...7");
    _logs.emplace_back("Valty &&Val...8");
    _logs.emplace_back("Valty &&Val...asd");
    _logs.emplace_back("Valty &&Val...asdddd");
    _logs.emplace_back("Valty &&Val...wwqewqeq");
    _logs.emplace_back("Valty &&Val...cxvxcv");
    _logs.emplace_back("Valty &&Val...1");
    _logs.emplace_back("Valty &&Val...2");
    _logs.emplace_back("Valty &&Val...3");
    _logs.emplace_back("Valty &&Val...4");
    _logs.emplace_back("Valty &&Val...5");
    _logs.emplace_back("Valty &&Val...6");
    _logs.emplace_back("Valty &&Val...7");
    _logs.emplace_back("Valty &&Val...8");
    _logs.emplace_back("Valty &&Val...asd");
    _logs.emplace_back("Valty &&Val...asdddd");
    _logs.emplace_back("Valty &&Val...wwqewqeq");
    _logs.emplace_back("Valty &&Val...cxvxcv");
    _logs.emplace_back("Valty &&Val...1");
    _logs.emplace_back("Valty &&Val...2");
    _logs.emplace_back("Valty &&Val...3");
    _logs.emplace_back("Valty &&Val...4");
    _logs.emplace_back("Valty &&Val...5");
    _logs.emplace_back("Valty &&Val...6");
    _logs.emplace_back("Valty &&Val...7");
    _logs.emplace_back("Valty &&Val...8");
    _logs.emplace_back("Valty &&Val...asd");
    _logs.emplace_back("Valty &&Val...asdddd");
    _logs.emplace_back("Valty &&Val...wwqewqeq");
    _logs.emplace_back("Valty &&Val...cxvxcv");

    Component log_buffer = [this]()
    {
        Component log_buffer = Renderer(
            [this]()
            {
                Elements log_text_elements;
                for (const std::string& log_str : _logs)
                {
                    log_text_elements.emplace_back(text(log_str) | xflex);
                }

                return vbox(log_text_elements) | xflex;
            });

        Component log_buffer_scroll = Renderer(log_buffer,
                                               [this, log_buffer]()
                                               {
                                                   return log_buffer->Render() |
                                                          focusPositionRelative(0, log_buffer_focus_pos_relative) |
                                                          vscroll_indicator | yframe | borderLight | xflex |
                                                          size(ftxui::HEIGHT, ftxui::LESS_THAN, log_buffer_height);
                                               });

        Component log_buffer_scroll_hoverable = Hoverable(log_buffer_scroll,
                                                          [this, log_buffer_scroll](bool hovered)
                                                          {
                                                              log_buffer_hovered = hovered;
                                                              if (hovered)
                                                              {
                                                                  log_buffer_scroll->TakeFocus();
                                                              }
                                                          });

        Component log_buffer_scroll_interactive = CatchEvent(
            log_buffer_scroll_hoverable,
            [this, log_buffer_scroll_hoverable](Event event)
            {
                if (!log_buffer_hovered && log_buffer_expanded)
                {
                    return false;
                }

                if (event.is_mouse() && event.mouse().motion == Mouse::Motion::Pressed)
                {
                    if (event.mouse().button == Mouse::WheelUp)
                    {
                        log_buffer_focus_pos_relative =
                            std::clamp(log_buffer_focus_pos_relative -
                                           (1.f / static_cast<float>(_logs.size()) * log_buffer_scroll_speed),
                                       0.f, 1.f);
                    }
                    else if (event.mouse().button == Mouse::WheelDown)
                    {
                        log_buffer_focus_pos_relative =
                            std::clamp(log_buffer_focus_pos_relative +
                                           (1.f / static_cast<float>(_logs.size()) * log_buffer_scroll_speed),
                                       0.f, 1.f);
                    }
                    return true;
                }

                return false;
            });

        Component log_buffer_scroll_interactive_with_filler =
            Container::Vertical({Renderer([]() { return filler(); }), log_buffer_scroll_interactive | clear_under});

        Component log_buffer_scroll_interactive_with_filler_maybe =
            Maybe(log_buffer_scroll_interactive_with_filler, [this]() { return log_buffer_expanded; });

        return log_buffer_scroll_interactive_with_filler_maybe;
    }();

    Component log_buffer_mini = [this]()
    {
        // === BUFFER ===
        Component log_buffer_mini =
            Renderer([this]() { return text(_logs.empty() ? "" : _logs.back()) | borderLight | xflex; });

        Component log_buffer_mini_hoverable =
            Hoverable(log_buffer_mini, [this](bool hovered) { log_buffer_mini_hovered = hovered; });

        Component log_buffer_mini_interactive =
            CatchEvent(log_buffer_mini_hoverable,
                       [this](Event event)
                       {
                           if (!log_buffer_mini_hovered)
                           {
                               return false;
                           }

                           if (event.is_mouse() && event.mouse().motion == Mouse::Pressed)
                           {
                               if (event.mouse().button == Mouse::Left)
                               {
                                   log_buffer_expanded = !log_buffer_expanded;
                               }
                               return true;
                           }
                           return false;
                       });

        // === CLEAR BUTTON ===
        Component log_buffer_clear_button = Renderer([]() { return text("Clear Logs") | borderLight; });

        Component log_buffer_clear_button_hoverable =
            Hoverable(log_buffer_clear_button, [this](bool hovered) { log_buffer_clear_button_hovered = hovered; });

        Component log_buffer_clear_button_interactive =
            CatchEvent(log_buffer_clear_button_hoverable,
                       [this](Event event)
                       {
                           if (!log_buffer_clear_button_hovered)
                           {
                               return false;
                           }

                           if (event.is_mouse() && event.mouse().motion == Mouse::Pressed)
                           {
                               if (event.mouse().button == Mouse::Left)
                               {
                                   _logs.clear();
                               }
                               return true;
                           }
                           return false;
                       });

        // === LOG BUFFER MINI WITH CLEAR BUTTON ===
        Component log_buffer_mini_with_clear_button =
            Container::Horizontal({log_buffer_mini_interactive, log_buffer_clear_button_interactive});

        return log_buffer_mini_with_clear_button;
    }();

    Component file_list = [this]()
    {
        MenuOption file_list_menu_option = MenuOption::Vertical();
        file_list_menu_option.entries = &_file_list_entries;
        file_list_menu_option.selected = &_file_list_selected_index;
        file_list_menu_option.on_change = [this]()
        {
            
            if (_file_list_selected_index < _filtered_path_objects.size())
            {
                _file_list_selected_path_object = _filtered_path_objects[_file_list_selected_index];
            }
            else
            {
                _file_list_selected_path_object = {};
            }
        };

        Component file_list_menu = Menu(file_list_menu_option);

        return file_list_menu | flex;
    }();

    Component workspace = file_list | borderLight;

    Component workspace_with_log_buffer = Container::Stacked({log_buffer, workspace});

    Component tui_root = Container::Vertical({workspace_with_log_buffer | flex, log_buffer_mini});

    ScreenInteractive screen = ScreenInteractive::Fullscreen();
    screen.Loop(tui_root);
}

} // namespace path_tag_editor