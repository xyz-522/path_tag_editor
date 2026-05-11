#include "path_tag_editor_tui/path_tag_editor_tui.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/mouse.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/dom/table.hpp"
#include "ftxui/util/ref.hpp"
#include "path_object.h"
#include "path_object_collection.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <format>
#include <functional>
#include <iterator>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace path_tag_editor
{

void path_tag_editor_tui::test()
{
    _config = std::make_shared<config>();
    _path_object_collection = std::make_shared<path_object_collection>();

    _path_object_collection->add_path("./123.jpg");
    _path_object_collection->add_path("./234.jpg");
    _path_object_collection->add_path("./345.jpg");
    _path_object_collection->add_path("./456.jpg");
    _path_object_collection->add_path("./567.jpg");
    _path_object_collection->add_path("./123.jpg");
    _path_object_collection->add_path("./234.jpg");
    _path_object_collection->add_path("./345.jpg");
    _path_object_collection->add_path("./456.jpg");
    _path_object_collection->add_path("./567.jpg");
}

void path_tag_editor_tui::start_tui()
{
    using namespace ftxui;

    // std::system("start E:/8__CLUSTER/A0A01F269B40A25857B0224E53E7AFC6__Sticker.jpg");

    _config = std::make_shared<config>();
    _path_object_collection = std::make_shared<path_object_collection>();

    // _update_path_object_filter();

    _path_object_collection->add_path("./123__t1_t2_t3.jpg");
    _path_object_collection->add_path("./234__t1_t2_t3.jpg");
    _path_object_collection->add_path("./345__t1_t2_t3.jpg");
    _path_object_collection->add_path("./456__t1_t2_t3.jpg");
    _path_object_collection->add_path("./567__t1_t2_t3.jpg");
    _path_object_collection->add_path("./123__t1_t2_t3.jpg");
    _path_object_collection->add_path("./234__t1_t2_t3.jpg");
    _path_object_collection->add_path("./345__t1_t2_t3.jpg");
    _path_object_collection->add_path("./456__t1_t2_t3.jpg");
    _path_object_collection->add_path("./567__t1_t2_t3.jpg");

    // _filtered_path_objects = _path_object_collection->filter_path_objects();

    // _file_list_entries.clear();
    // for (const std::weak_ptr<path_object>& po : _filtered_path_objects)
    // {
    //     if (po.expired())
    //     {
    //         _file_list_entries.emplace_back("INVALID");
    //         continue;
    //     }

    //     _file_list_entries.emplace_back(po.lock()->get_raw_info().get_full_base_name());
    // }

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

    ScreenInteractive screen = ScreenInteractive::Fullscreen();

    // === LOG BUFFER ===

#pragma region LOG_BUFFER

    Component log_buffer = [this]()
    {
        Component log_buffer = Renderer(
            [this]()
            {
                Elements log_text_elements;
                int log_index = 0;
                for (const std::string& log_str : _logs)
                {
                    log_text_elements.emplace_back(paragraph(std::to_string(log_index) + "| " + log_str) | xflex);
                    ++log_index;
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

    Component log_buffer_mini = [this, log_buffer]()
    {
        // === BUFFER ===
        Component log_buffer_mini = Renderer(
            [this]()
            {
                return text(_logs.empty() ? "" : std::to_string(_logs.size() - 1) + "| " + _logs.back()) | borderLight |
                       xflex;
            });

        Component log_buffer_mini_hoverable =
            Hoverable(log_buffer_mini, [this](bool hovered) { log_buffer_mini_hovered = hovered; });

        Component log_buffer_mini_interactive =
            CatchEvent(log_buffer_mini_hoverable,
                       [this, log_buffer](Event event)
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
                                   if (log_buffer_expanded)
                                   {
                                       log_buffer->TakeFocus();
                                   }
                               }
                               return true;
                           }
                           return false;
                       });

        return log_buffer_mini_interactive;
    }();

    Component log_clear_button = [this]()
    {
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

        return log_buffer_clear_button_interactive;
    }();

    Component log_buffer_mini_with_clear_button = Container::Horizontal({log_buffer_mini, log_clear_button});

#pragma endregion

    // === FILE LIST ===

#pragma region FILE_LIST

    Component file_list_filter = [this]()
    {
        InputOption filter_input_option = InputOption::Default();
        filter_input_option.multiline = false;
        // filter_input_option.on_change = [this] { _update_path_object_filter(); };

        Component filter_input = Input(&_file_list_filter_string, "Enter to set filter", filter_input_option);

        Component sort_toggle_a =
            Toggle(ConstStringListRef({"None", "A-Z", "Ext", "Dirty"}), &_file_list__sort_toggle_a_index);
        Component sort_toggle_b = Toggle(ConstStringListRef({
                                             "Asc",
                                             "Desc",
                                         }),
                                         &_file_list__sort_toggle_b_index);

        // Component refresh_button = Button("Refresh", [this] { _update_path_object_filter(); },
        // ButtonOption::Ascii());

        // Component sort_toggle_with_refresh_button = Container::Horizontal({sort_toggle_a | flex, refresh_button});

        Component file_list_filter_with_sort =
            Container::Vertical({filter_input, sort_toggle_a, sort_toggle_b}) | borderLight;

        return file_list_filter_with_sort;
    }();

    Component file_list = [this]()
    {
        MenuOption file_list_menu_option = MenuOption::Vertical();
        file_list_menu_option.entries = &_file_list_entries;
        file_list_menu_option.selected = &_file_list_selected_index;
        // file_list_menu_option.on_change = [this]()
        // {
        //     if (_file_list_selected_index < _filtered_path_objects.size())
        //     {
        //         _file_list_selected_path_object = _filtered_path_objects[_file_list_selected_index];
        //     }
        //     else
        //     {
        //         _file_list_selected_path_object = {};
        //     }
        // };

        Component file_list_menu = Menu(file_list_menu_option);

        Component file_list_menu_update = Renderer(
            file_list_menu,
            [this, file_list_menu]()
            {
                // === FILTER PATH OBJECTS ===
                std::vector<std::weak_ptr<path_object>> filtered_path_objects = {};
                filtered_path_objects.reserve(_path_object_collection->get_path_objects().size());

                const auto filter_func = [this]()
                {
                    if (_file_list_filter_string.empty())
                    {
                        return path_object_collection::filter_func_type([](const std::shared_ptr<path_object>& po)
                                                                        { return true; });
                    }

                    return path_object_collection::filter_func_type(
                        [this](const std::shared_ptr<path_object>& po)
                        {
                            return po->get_raw_info().get_full_base_name().find(_file_list_filter_string) !=
                                   std::string::npos;
                        });
                }();

                const auto sort_func = [this]()
                {
                    switch (_file_list__sort_toggle_b_index)
                    {
                    default:
                    case 0:
                        switch (_file_list__sort_toggle_a_index)
                        {
                        default:
                        case 0: // none
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                { return true; });
                        case 1: // a - z
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return a.lock()->get_raw_info().get_full_base_name() <
                                           b.lock()->get_raw_info().get_full_base_name();
                                });
                        case 2: // ext
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return a.lock()->get_raw_info().get_extension() <
                                           b.lock()->get_raw_info().get_extension();
                                });
                        case 3: // dirty
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return a.lock()->is_editable_info_dirty() && !b.lock()->is_editable_info_dirty();
                                });
                        }
                    case 1:
                        switch (_file_list__sort_toggle_a_index)
                        {
                        default:
                        case 0: // none
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                { return true; });
                        case 1: // a - z
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return a.lock()->get_raw_info().get_full_base_name() >
                                           b.lock()->get_raw_info().get_full_base_name();
                                });
                        case 2: // ext
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return a.lock()->get_raw_info().get_extension() >
                                           b.lock()->get_raw_info().get_extension();
                                });
                        case 3: // dirty
                            return path_object_collection::sort_func_type(
                                [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                                {
                                    if (a.expired() || b.expired())
                                    {
                                        if (a.expired() && !b.expired())
                                        {
                                            return false;
                                        }
                                        return true;
                                    }

                                    return !a.lock()->is_editable_info_dirty() && b.lock()->is_editable_info_dirty();
                                });
                        }
                    }
                }();

                filtered_path_objects = _path_object_collection->filter_path_objects(filter_func, sort_func);

                // === CREATE MENU ENTRIES ===
                _file_list_entries.clear();
                for (const std::weak_ptr<path_object>& po : filtered_path_objects)
                {
                    if (po.expired())
                    {
                        _file_list_entries.emplace_back("INVALID");
                    }
                    else
                    {
                        _file_list_entries.emplace_back(po.lock()->get_raw_info().get_full_base_name() +
                                                        (po.lock()->is_editable_info_dirty() ? "*" : ""));
                    }
                }

                // === UPDATE SELECTED INDEX ===

                // perfer select the same path object after refresh
                bool same_path_object_found = false;
                if (!_file_list_selected_path_object.expired())
                {
                    for (size_t i = 0; i < filtered_path_objects.size(); ++i)
                    {
                        if (filtered_path_objects[i].expired())
                        {
                            continue;
                        }

                        if (filtered_path_objects[i].lock() == _file_list_selected_path_object.lock())
                        {
                            _file_list_selected_index = i;
                            same_path_object_found = true;
                            break;
                        }
                    }
                }

                if (!same_path_object_found)
                {
                    if (_file_list_selected_index >= _file_list_entries.size())
                    {
                        _file_list_selected_index =
                            _file_list_entries.size() - 1 < 0 ? 0 : _file_list_entries.size() - 1;
                    }
                }

                // === UPDATE SELECTED PATH OBJECT ===
                if (_file_list_selected_index < filtered_path_objects.size())
                {
                    _file_list_selected_path_object = filtered_path_objects[_file_list_selected_index];
                }
                else
                {
                    _file_list_selected_path_object = {};
                }

                return file_list_menu->Render();
            });

        Component file_list_menu_scroll =
            Renderer(file_list_menu_update,
                     [this, file_list_menu_update]()
                     {
                         return file_list_menu_update->Render() | flex |
                                focusPositionRelative(0, _file_list_entries.size() > 0
                                                             ? static_cast<float>(_file_list_selected_index) /
                                                                   static_cast<float>(_file_list_entries.size())
                                                             : 0.f) |
                                vscroll_indicator | yframe;
                     });

        return file_list_menu_scroll;
    }();

    Component file_list_with_filter = Container::Vertical({file_list_filter, file_list});

#pragma endregion

    // === EDIT TAB ===

#pragma region EDIT_TAB

    Component edit_tab_edit = [this]()
    {
        const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

        // === DIRTY ===
        Component dirty = Renderer(
            [this]()
            {
                Element title = text("Dirty:") | bgcolor(Color::GrayLight) | color(Color::Black);

                if (_file_list_selected_path_object.expired())
                {
                    return vbox({title, text("No file selected")});
                }

                const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                Element dirty = text(po->is_editable_info_dirty() ? "TRUE" : "FALSE") | xflex;

                return vbox({title, dirty});
            });

        // === PATH ===
        Component path = Renderer(
            [this]()
            {
                Element title = text("Path:") | bgcolor(Color::GrayLight) | color(Color::Black);

                if (_file_list_selected_path_object.expired())
                {
                    return vbox({title, text("No file selected")});
                }

                const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                Element raw = text(po->get_raw_path().string()) | xflex;
                Element edit = text(po->get_raw_path().parent_path() / po->get_editable_info().get_full_base_name());

                return vbox({title, raw, edit});
            });

        // === FULL BASE NAME ===
        InputOption full_base_name_input_option = InputOption::Default();
        full_base_name_input_option.content = &_edit_tab_edit__full_base_name;
        full_base_name_input_option.multiline = false;
        full_base_name_input_option.on_change = [this]()
        {
            if (_file_list_selected_path_object.expired())
            {
                return;
            }

            const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
            po->get_editable_info().set_full_base_name(_edit_tab_edit__full_base_name);
        };
        Component full_base_name_input = Input(full_base_name_input_option);
        Component full_base_name =
            Renderer(full_base_name_input,
                     [this, full_base_name_input]()
                     {
                         Element title = text("Full Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                         if (_file_list_selected_path_object.expired())
                         {
                             return vbox({title, text("No file selected")});
                         }

                         std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                         _edit_tab_edit__full_base_name = po->get_editable_info().get_full_base_name();

                         Element raw = text(po->get_raw_info().get_full_base_name()) | xflex;
                         Element edit = full_base_name_input->Render() | xflex;

                         return vbox({title, raw, edit});
                     });

        // === BASE NAME ===
        InputOption base_name_input_option = InputOption::Default();
        base_name_input_option.content = &_edit_tab_edit__base_name;
        base_name_input_option.multiline = false;
        base_name_input_option.on_change = [this]()
        {
            if (_file_list_selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
            po->get_editable_info().set_base_name(_edit_tab_edit__base_name);
        };
        Component base_name_input = Input(base_name_input_option);
        Component base_name = Renderer(base_name_input,
                                       [this, base_name_input]()
                                       {
                                           Element title =
                                               text("Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                           if (_file_list_selected_path_object.expired())
                                           {
                                               return vbox({title, text("No file selected")});
                                           }

                                           std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                                           _edit_tab_edit__base_name = po->get_editable_info().get_base_name();

                                           Element raw = text(po->get_raw_info().get_base_name()) | xflex;
                                           Element edit = base_name_input->Render() | xflex;

                                           return vbox({title, raw, edit});
                                       });

        // === NAME SECTION ===
        InputOption name_section_input_option = InputOption::Default();
        name_section_input_option.content = &_edit_tab_edit__name_section;
        name_section_input_option.multiline = false;
        name_section_input_option.on_change = [this]()
        {
            if (_file_list_selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
            po->get_editable_info().set_name_section(_edit_tab_edit__name_section);
        };
        Component name_section_input = Input(name_section_input_option);
        Component name_section =
            Renderer(name_section_input,
                     [this, name_section_input]()
                     {
                         Element title = text("Name Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                         if (_file_list_selected_path_object.expired())
                         {
                             return vbox({title, text("No file selected")});
                         }

                         std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                         _edit_tab_edit__name_section = po->get_editable_info().get_name_section();

                         Element raw = text(po->get_raw_info().get_name_section()) | xflex;
                         Element edit = name_section_input->Render() | xflex;

                         return vbox({title, raw, edit});
                     });

        // === TAG SECTION ===
        InputOption tag_section_input_option = InputOption::Default();
        tag_section_input_option.content = &_edit_tab_edit__tag_section;
        tag_section_input_option.multiline = false;
        tag_section_input_option.on_change = [this]()
        {
            if (_file_list_selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
            po->get_editable_info().set_tag_section(_edit_tab_edit__tag_section);
        };
        Component tag_section_input = Input(tag_section_input_option);
        Component tag_section = Renderer(tag_section_input,
                                         [this, tag_section_input]()
                                         {
                                             Element title =
                                                 text("Tag Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                             if (_file_list_selected_path_object.expired())
                                             {
                                                 return vbox({title, text("No file selected")});
                                             }

                                             std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                                             _edit_tab_edit__tag_section = po->get_editable_info().get_tag_section();

                                             Element raw = text(po->get_raw_info().get_tag_section()) | xflex;
                                             Element edit = tag_section_input->Render() | xflex;

                                             return vbox({title, raw, edit});
                                         });

        // === EXTENSION ===
        InputOption extension_input_option = InputOption::Default();
        extension_input_option.content = &_edit_tab_edit__extension;
        extension_input_option.multiline = false;
        extension_input_option.on_change = [this]()
        {
            if (_file_list_selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
            po->get_editable_info().set_extension(_edit_tab_edit__extension);
        };
        Component extension_input = Input(extension_input_option);
        Component extension = Renderer(extension_input,
                                       [this, extension_input]()
                                       {
                                           Element title =
                                               text("Extension:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                           if (_file_list_selected_path_object.expired())
                                           {
                                               return vbox({title, text("No file selected")});
                                           }

                                           std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                                           _edit_tab_edit__extension = po->get_editable_info().get_extension();

                                           Element raw = text(po->get_raw_info().get_extension()) | xflex;
                                           Element edit = extension_input->Render() | xflex;

                                           return vbox({title, raw, edit});
                                       });

        return Container::Vertical({dirty, path, full_base_name, base_name, name_section, tag_section, extension});
    }();

    Component edit_tab_buttons = [this]()
    {
        Component apply = Button(
            "Apply",
            [this]()
            {
                if (_file_list_selected_path_object.expired())
                {
                    return;
                }

                const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                if (po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = po->get_raw_path();
                    const std::filesystem::path new_path = po->get_edited_path();
                    std::string error_msg;

                    if (po->apply_editable_info(&error_msg))
                    {
                        _logs.emplace_back("rename success: " + raw_path.string() + " -> " + new_path.string());
                    }
                    else
                    {
                        _logs.emplace_back("rename failed: " + raw_path.string() + " -> " + new_path.string() +
                                           ": \nerr msg: " + error_msg);
                    }
                }
            },
            ButtonOption::Ascii());

        Component apply_all = Button(
            "Apply All",
            [this]()
            {
                for (const std::shared_ptr<path_object> po : _path_object_collection->get_path_objects())
                {
                    if (po->is_editable_info_dirty())
                    {
                        const std::filesystem::path raw_path = po->get_raw_path();
                        const std::filesystem::path new_path = po->get_edited_path();
                        std::string error_msg;

                        if (po->apply_editable_info(&error_msg))
                        {
                            _logs.emplace_back("rename success: " + raw_path.string() + " -> " + new_path.string());
                        }
                        else
                        {
                            _logs.emplace_back("rename failed: " + raw_path.string() + " -> " + new_path.string() +
                                               ": " + error_msg);
                        }
                    }
                }
            },
            ButtonOption::Ascii());

        Component discard = Button(
            "Discard",
            [this]()
            {
                if (_file_list_selected_path_object.expired())
                {
                    return;
                }

                std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();
                if (po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = po->get_raw_path();
                    const std::filesystem::path new_path = po->get_edited_path();

                    po->get_editable_info() = po->get_raw_info();

                    _logs.emplace_back("discard edit: " + raw_path.string() + " -x-> " + new_path.string());
                }
            },
            ButtonOption::Ascii());

        Component discard_all = Button(
            "Discard All",
            [this]()
            {
                for (const std::shared_ptr<path_object> po : _path_object_collection->get_path_objects())
                {
                    if (po->is_editable_info_dirty())
                    {
                        const std::filesystem::path raw_path = po->get_raw_path();
                        const std::filesystem::path new_path = po->get_edited_path();

                        po->get_editable_info() = po->get_raw_info();

                        _logs.emplace_back("discard edit: " + raw_path.string() + " -x-> " + new_path.string());
                    }
                }
            },
            ButtonOption::Ascii());

        Component next = Button(
            "Next",
            [this]()
            {
                _file_list_selected_index = (_file_list_selected_index + 1) % _file_list_entries.size();

                // if (_file_list_selected_index < _filtered_path_objects.size())
                // {
                //     _file_list_selected_path_object = _filtered_path_objects[_file_list_selected_index];
                // }
                // else
                // {
                //     _file_list_selected_path_object = {};
                // }
            },
            ButtonOption::Ascii());

        Component previous = Button(
            "Previous",
            [this]()
            {
                --_file_list_selected_index;
                if (_file_list_selected_index < 0)
                {
                    _file_list_selected_index = _file_list_entries.size() - 1;
                    if (_file_list_selected_index < 0)
                    {
                        _file_list_selected_index = 0;
                    }
                }

                // if (_file_list_selected_index < _filtered_path_objects.size())
                // {
                //     _file_list_selected_path_object = _filtered_path_objects[_file_list_selected_index];
                // }
                // else
                // {
                //     _file_list_selected_path_object = {};
                // }
            },
            ButtonOption::Ascii());

        return Container::Horizontal({Container::Vertical({apply, apply_all}),
                                      Container::Vertical({discard, discard_all}),
                                      Container::Vertical({next, previous})}) |
               borderLight | xflex;
    }();

    Component edit_tab_cmd = [this]()
    {
        Component front_cmd = Input(&_edit_tab_cmd__front, "No front cmd");
        Component insert_toggle = Toggle(ConstStringListRef({"None", "Raw", "Edited"}), &_edit_tab_cmd__insert_toggle);
        Component back_cmd = Input(&_edit_tab_cmd__back, "No back cmd");

        Component cmd = Renderer(
            [this]()
            {
                const std::string insert_str = [this]() -> std::string
                {
                    if (_file_list_selected_path_object.expired())
                    {
                        return "";
                    }

                    switch (_edit_tab_cmd__insert_toggle)
                    {
                    case 0:
                        return "";
                    case 1:
                        return _file_list_selected_path_object.lock()->get_raw_path().string();
                    case 2:
                        return _file_list_selected_path_object.lock()->get_edited_path().string();
                    default:
                        return "";
                    }
                }();

                _edit_tab_cmd__full_cmd = _edit_tab_cmd__front + insert_str + _edit_tab_cmd__back;
                return text(_edit_tab_cmd__full_cmd);
            });

        Component run_button = Button(
            "Run",
            [this]()
            {
                int result = std::system(_edit_tab_cmd__full_cmd.c_str());
                _logs.emplace_back("run cmd: " + _edit_tab_cmd__full_cmd + ": \nresult: " + std::to_string(result));
            },
            ButtonOption::Ascii());

        return Container::Vertical({front_cmd, insert_toggle, back_cmd, Renderer([]() { return separator(); }),
                                    Container::Horizontal({cmd | xflex, run_button})}) |
               borderLight | xflex;
    }();

    Component edit_tab_flow = Container::Vertical({edit_tab_edit, edit_tab_buttons, edit_tab_cmd}) | flex;

    Component edit_tag_tags_filter = [this]()
    {
        InputOption filter_input_option = InputOption::Default();
        filter_input_option.multiline = false;
        Component filter_input = Input(&_edit_tab_tags_filter__filter_str, "Enter to set filter", filter_input_option);

        Component sort_toggle_a =
            Toggle(ConstStringListRef({"None", "A-Z"}), &_edit_tab_tags_filter__sort_toggle_index_a);
        Component sort_toggle_b =
            Toggle(ConstStringListRef({"Asc", "Desc"}), &_edit_tab_tags_filter__sort_toggle_index_b);

        return Container::Vertical({filter_input, sort_toggle_a, sort_toggle_b}) | borderLight | xflex;
    }();

    Component edit_tab_tags = [this]()
    {
        Component tag_vertical = Container::Vertical({});
        Component tag_editor = Renderer(
            tag_vertical,
            [this, tag_vertical]()
            {
                tag_vertical->DetachAllChildren();

                // === HANDLE NOTHING SELECTED ===
                if (_file_list_selected_path_object.expired())
                {
                    tag_vertical->Add(Renderer([this]() { return text("Nothing selected"); }) | xflex);
                    return tag_vertical->Render();
                }

                // === FILTER ALL TAGS ===
                std::unordered_set<std::string> filtered_tags;
                filtered_tags.reserve(_path_object_collection->get_path_objects().size() * 5);

                for (const std::shared_ptr<path_object>& po : _path_object_collection->get_path_objects())
                {
                    filtered_tags.insert(po->get_raw_info().get_tags().begin(), po->get_raw_info().get_tags().end());
                    filtered_tags.insert(po->get_editable_info().get_tags().begin(),
                                         po->get_editable_info().get_tags().end());
                }

                if (!_edit_tab_tags_filter__filter_str.empty())
                {
                    std::erase_if(filtered_tags, [this](const std::string& tag)
                                  { return tag.find(_edit_tab_tags_filter__filter_str) == tag.npos; });
                }

                // === SORT TAGS ===
                std::vector<std::string> ordered_tags;
                ordered_tags.reserve(filtered_tags.size());
                ordered_tags.insert(ordered_tags.end(), filtered_tags.begin(), filtered_tags.end());

                if (_edit_tab_tags_filter__sort_toggle_index_a == 1)
                {
                    if (_edit_tab_tags_filter__sort_toggle_index_b == 0)
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end());
                    }
                    else
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end(), std::greater<std::string>());
                    }
                }

                // === CREATE CHECK BOXES ===
                const std::shared_ptr<path_object> po = _file_list_selected_path_object.lock();

                for (const std::string& tag : ordered_tags)
                {
                    CheckboxOption checkbox_option = CheckboxOption::Simple();
                    checkbox_option.label = tag;
                    checkbox_option.checked = po->get_editable_info().get_tags().contains(tag);
                    checkbox_option.on_change = [tag, po]()
                    {
                        if (po->get_editable_info().get_tags().contains(tag))
                        {
                            po->get_editable_info().remove_tag(tag);
                        }
                        else
                        {
                            po->get_editable_info().add_tag(tag);
                        }
                    };

                    tag_vertical->Add(Checkbox(checkbox_option) | xflex);
                }

                return tag_vertical->Render();
            });

        return tag_editor;
    }();

    Component edit_tab_tags_with_filter = Container::Vertical({edit_tag_tags_filter, edit_tab_tags}) | flex;

#pragma endregion

    // === FILES TAB ===

#pragma region FILES_TAB

    Component files_tab = [this]()
    {
        InputOption files_input_option = InputOption::Default();
        files_input_option.placeholder = "Enter path here to add";

        Component files_input =
            Input(&_files_tab__path_input_str, "Enter path here to add, one per line", files_input_option);

        Component add_button = Button(
            "Add",
            [this]()
            {
                if (_files_tab__path_input_str.empty())
                {
                    return;
                }

                std::stringstream ss(_files_tab__path_input_str);
                std::string line;
                while (std::getline(ss, line))
                {
                    if (!line.empty())
                    {
                        if (std::filesystem::exists(line))
                        {
                            _path_object_collection->add_path(line);
                            _logs.emplace_back("add path: " + line);
                        }
                        else
                        {
                            _logs.emplace_back("add path failed: " + line + ": \npath does not exist");
                        }
                    }
                }
            },
            ButtonOption::Ascii());

        Component remove_selected_button = Button(
            "Remove Selected",
            [this]()
            {
                if (_file_list_selected_path_object.expired())
                {
                    return;
                }

                _logs.emplace_back("remove path: " + _file_list_selected_path_object.lock()->get_raw_path().string());
                _path_object_collection->remove(_file_list_selected_path_object.lock());
            },
            ButtonOption::Ascii());

        Component remove_all_button = Button(
            "Remove All",
            [this]()
            {
                _logs.emplace_back("remove all paths");
                _path_object_collection->clear_paths();
            },
            ButtonOption::Ascii());

        return Container::Vertical(
            {files_input | xflex,
             Container::Vertical({add_button, remove_selected_button, remove_all_button}) | borderLight | xflex});
    }();

#pragma endregion

    // === COMBINE WIDGETS ===

#pragma region COMBINE_WIDGETS

    Component edit_tab = ResizableSplitRight(edit_tab_tags_with_filter, edit_tab_flow, &_edit_tab__tags_split_size);

    Component tab = [this, edit_tab, files_tab]()
    {
        Component tab_toggle = Toggle(ConstStringListRef({"Edit", "Files"}), &_tab_index);

        Component tab = Container::Tab({edit_tab | flex, files_tab | flex}, &_tab_index);

        return Container::Vertical({tab_toggle, Renderer([]() { return separator(); }), tab}) | flex;
    }();

    Component workspace = ResizableSplitLeft(file_list_with_filter, tab, &_file_list_split_size);

    Component workspace_with_log_buffer = Container::Stacked({log_buffer, workspace});

    Component tui_root = Container::Vertical({workspace_with_log_buffer | flex, log_buffer_mini_with_clear_button});

#pragma endregion

    screen.Loop(tui_root);
}

// void path_tag_editor_tui::_update_path_object_filter()
// {
//     // === UPDATE FILTERED PATH OBJECTS ===
//     if (_file_list_filter_string.empty())
//     {
//         _filtered_path_objects = _path_object_collection->filter_path_objects();
//     }
//     else
//     {
//         const auto filter_func = [this](const std::shared_ptr<path_object>& po)
//         { return po->get_raw_info().get_full_base_name().find(_file_list_filter_string) != std::string::npos; };

//         const auto sort_func = [this]()
//         {
//             switch (0)
//             {
//             case 0: // none
//                 return path_object_collection::sort_func_type(
//                     [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b) { return true; });
//             case 1: // a - z
//                 return path_object_collection::sort_func_type(
//                     [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
//                     {
//                         if (a.expired() || b.expired())
//                         {
//                             return true;
//                         }

//                         return a.lock()->get_raw_info().get_full_base_name() <
//                                b.lock()->get_raw_info().get_full_base_name();
//                     });
//             case 2: // z - a
//                 return path_object_collection::sort_func_type(
//                     [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
//                     {
//                         if (a.expired() || b.expired())
//                         {
//                             return true;
//                         }

//                         return a.lock()->get_raw_info().get_full_base_name() >
//                                b.lock()->get_raw_info().get_full_base_name();
//                     });
//             case 3: // ext
//                 return path_object_collection::sort_func_type(
//                     [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
//                     {
//                         if (a.expired() || b.expired())
//                         {
//                             return true;
//                         }

//                         return a.lock()->get_raw_info().get_extension() < b.lock()->get_raw_info().get_extension();
//                     });
//             default: // default none
//                 return path_object_collection::sort_func_type(
//                     [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b) { return true; });
//             }
//         }();

//         _filtered_path_objects = _path_object_collection->filter_path_objects(filter_func, sort_func);
//     }

//     // === UPDATE FILE LIST ===
//     _file_list_entries.clear();
//     for (const std::weak_ptr<path_object>& po : _filtered_path_objects)
//     {
//         _file_list_entries.push_back(po.lock()->get_raw_info().get_full_base_name());
//     }

//     if (_file_list_selected_index >= _filtered_path_objects.size())
//     {
//         _file_list_selected_index = _filtered_path_objects.size() - 1 < 0 ? 0 : _filtered_path_objects.size() - 1;
//     }

//     if (_file_list_selected_index < _filtered_path_objects.size())
//     {
//         _file_list_selected_path_object = _filtered_path_objects[_file_list_selected_index];
//     }
//     else
//     {
//         _file_list_selected_path_object = {};
//     }
// }

} // namespace path_tag_editor