#include "path_tag_editor_tui/path_tag_editor_tui.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "ftxui/component/component_options.hpp"
#include "ftxui/component/mouse.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/util/ref.hpp"
#include "path_object.h"
#include "path_object_collection.h"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <unordered_set>
#include <vector>

namespace path_tag_editor
{

path_tag_editor_tui::path_tag_editor_tui()
{
    _config = std::make_shared<config>();
    _path_object_collection = std::make_shared<path_object_collection>();
}

std::weak_ptr<path_object_collection> path_tag_editor_tui::get_path_object_collection() const
{
    return _path_object_collection;
}

void path_tag_editor_tui::add_path(const std::filesystem::path& path)
{
    if (std::filesystem::exists(path))
    {
        _path_object_collection->add_path(path);
        _logs.emplace_back("add path: " + path.string());
    }
    else
    {
        _logs.emplace_back("add path failed: " + path.string() + ": \npath does not exist");
    }
}

void path_tag_editor_tui::start_tui()
{
    using namespace ftxui;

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
                                                          focusPositionRelative(0, _log_buffer__focus_pos_relative) |
                                                          vscroll_indicator | yframe | borderHeavy | xflex |
                                                          size(ftxui::HEIGHT, ftxui::LESS_THAN, _log_buffer__height);
                                               });

        Component log_buffer_scroll_hoverable = Hoverable(log_buffer_scroll,
                                                          [this, log_buffer_scroll](bool hovered)
                                                          {
                                                              _log_buffer__hovered = hovered;
                                                              if (hovered)
                                                              {
                                                                  log_buffer_scroll->TakeFocus();
                                                              }
                                                          });

        Component log_buffer_scroll_interactive = CatchEvent(
            log_buffer_scroll_hoverable,
            [this, log_buffer_scroll_hoverable](Event event)
            {
                if (!_log_buffer__hovered && _log_buffer__expanded)
                {
                    return false;
                }

                if (event.is_mouse() && event.mouse().motion == Mouse::Motion::Pressed)
                {
                    if (event.mouse().button == Mouse::WheelUp)
                    {
                        _log_buffer__focus_pos_relative =
                            std::clamp(_log_buffer__focus_pos_relative -
                                           (1.f / static_cast<float>(_logs.size()) * _log_buffer__scroll_speed),
                                       0.f, 1.f);
                    }
                    else if (event.mouse().button == Mouse::WheelDown)
                    {
                        _log_buffer__focus_pos_relative =
                            std::clamp(_log_buffer__focus_pos_relative +
                                           (1.f / static_cast<float>(_logs.size()) * _log_buffer__scroll_speed),
                                       0.f, 1.f);
                    }
                    return true;
                }

                return false;
            });

        Component log_buffer_scroll_interactive_with_filler =
            Container::Vertical({Renderer([]() { return filler(); }), log_buffer_scroll_interactive | clear_under});

        Component log_buffer_scroll_interactive_with_filler_maybe =
            Maybe(log_buffer_scroll_interactive_with_filler, [this]() { return _log_buffer__expanded; });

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
            Hoverable(log_buffer_mini, [this](bool hovered) { _log_buffer__mini_buffer_hovered = hovered; });

        Component log_buffer_mini_interactive =
            CatchEvent(log_buffer_mini_hoverable,
                       [this, log_buffer](Event event)
                       {
                           if (!_log_buffer__mini_buffer_hovered)
                           {
                               return false;
                           }

                           if (event.is_mouse() && event.mouse().motion == Mouse::Pressed)
                           {
                               if (event.mouse().button == Mouse::Left)
                               {
                                   _log_buffer__expanded = !_log_buffer__expanded;
                                   if (_log_buffer__expanded)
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
            Hoverable(log_buffer_clear_button, [this](bool hovered) { _log_buffer__clear_button_hovered = hovered; });

        Component log_buffer_clear_button_interactive =
            CatchEvent(log_buffer_clear_button_hoverable,
                       [this](Event event)
                       {
                           if (!_log_buffer__clear_button_hovered)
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

        Component filter_input = Input(&_file_list__filter_string, "Enter to set filter", filter_input_option);

        Component filter_input_clear_button =
            Button("X", [this]() { _file_list__filter_string = ""; }, ButtonOption::Ascii());

        Component sort_toggle_a =
            Toggle(ConstStringListRef({"None", "A-Z", "Ext", "Dirty"}), &_file_list__sort_toggle_a_index);
        Component sort_toggle_b = Toggle(ConstStringListRef({
                                             "Asc",
                                             "Desc",
                                         }),
                                         &_file_list__sort_toggle_b_index);

        Component file_list_filter_with_sort =
            Container::Vertical({Container::Horizontal({filter_input | xflex, filter_input_clear_button}),
                                 sort_toggle_a, sort_toggle_b}) |
            borderLight;

        return file_list_filter_with_sort;
    }();

    Component file_list = [this]()
    {
        MenuOption file_list_menu_option = MenuOption::Vertical();
        file_list_menu_option.entries = &_file_list__entries;
        file_list_menu_option.selected = &_file_list__selected_index;
        file_list_menu_option.on_change = [this]()
        {
            if (_file_list__selected_index < _file_list__filtered_path_objects.size())
            {
                _file_list__selected_path_object = _file_list__filtered_path_objects[_file_list__selected_index];
            }
            else
            {
                _file_list__selected_path_object = {};
            }
        };

        Component file_list_menu = Menu(file_list_menu_option);

        Component file_list_menu_update = Renderer(
            file_list_menu,
            [this, file_list_menu]()
            {
                // === FILTER PATH OBJECTS ===
                _file_list__filtered_path_objects.reserve(_path_object_collection->get_path_objects().size());

                const auto filter_func = [this]()
                {
                    if (_file_list__filter_string.empty())
                    {
                        return path_object_collection::filter_func_type([](const std::shared_ptr<path_object>& po)
                                                                        { return true; });
                    }

                    return path_object_collection::filter_func_type(
                        [this](const std::shared_ptr<path_object>& po)
                        {
                            std::string lower_full_base_name = po->get_raw_info().get_full_base_name();
                            std::string lower_filter_string = _file_list__filter_string;

                            std::transform(lower_full_base_name.begin(), lower_full_base_name.end(),
                                           lower_full_base_name.begin(),
                                           [](unsigned char c) { return std::tolower(c); });
                            std::transform(lower_filter_string.begin(), lower_filter_string.end(),
                                           lower_filter_string.begin(),
                                           [](unsigned char c) { return std::tolower(c); });

                            return lower_full_base_name.find(lower_filter_string) != std::string::npos;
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

                _file_list__filtered_path_objects =
                    _path_object_collection->filter_path_objects(filter_func, sort_func);

                // === CREATE MENU ENTRIES ===
                _file_list__entries.clear();
                for (const std::weak_ptr<path_object>& po : _file_list__filtered_path_objects)
                {
                    if (po.expired())
                    {
                        _file_list__entries.emplace_back("INVALID");
                    }
                    else
                    {
                        _file_list__entries.emplace_back(po.lock()->get_raw_info().get_full_base_name() +
                                                         (po.lock()->is_editable_info_dirty() ? "*" : ""));
                    }
                }

                // === UPDATE SELECTED INDEX AND PATH OBJECT ===

                // perfer select the same path object after refresh
                bool same_path_object_found = false;
                if (!_file_list__selected_path_object.expired())
                {
                    for (size_t i = 0; i < _file_list__filtered_path_objects.size(); ++i)
                    {
                        if (_file_list__filtered_path_objects[i].expired())
                        {
                            continue;
                        }

                        if (_file_list__filtered_path_objects[i].lock() == _file_list__selected_path_object.lock())
                        {
                            _file_list__selected_index = i;
                            same_path_object_found = true;
                            break;
                        }
                    }
                }

                if (!same_path_object_found)
                {
                    if (_file_list__selected_index >= _file_list__entries.size())
                    {
                        _file_list__selected_index =
                            _file_list__entries.size() - 1 < 0 ? 0 : _file_list__entries.size() - 1;
                    }
                }

                if (_file_list__selected_index < _file_list__filtered_path_objects.size())
                {
                    _file_list__selected_path_object = _file_list__filtered_path_objects[_file_list__selected_index];
                }
                else
                {
                    _file_list__selected_path_object = {};
                }

                return file_list_menu->Render();
            });

        Component file_list_menu_scroll =
            Renderer(file_list_menu_update,
                     [this, file_list_menu_update]()
                     {
                         return file_list_menu_update->Render() | flex |
                                focusPositionRelative(0, _file_list__entries.size() > 0
                                                             ? static_cast<float>(_file_list__selected_index) /
                                                                   static_cast<float>(_file_list__entries.size())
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
        const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

        // === DIRTY ===
        Component dirty = Renderer(
            [this]()
            {
                Element title = text("Dirty:") | bgcolor(Color::GrayLight) | color(Color::Black);

                if (_file_list__selected_path_object.expired())
                {
                    return vbox({title, text("No file selected")});
                }

                const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                Element dirty = text(po->is_editable_info_dirty() ? "TRUE" : "FALSE") | xflex;

                return vbox({title, dirty});
            });

        // === PATH ===
        Component path = Renderer(
            [this]()
            {
                Element title = text("Path:") | bgcolor(Color::GrayLight) | color(Color::Black);

                if (_file_list__selected_path_object.expired())
                {
                    return vbox({title, text("No file selected")});
                }

                const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                Element raw = text(po->get_raw_path().string()) | xflex;
                Element edit = text(po->get_raw_path().parent_path() / po->get_editable_info().get_full_base_name());

                return vbox({title, raw, edit});
            });

        // === FULL BASE NAME ===
        InputOption full_base_name_input_option = InputOption::Default();
        full_base_name_input_option.content = &_edit_tab__edit_full_base_name;
        full_base_name_input_option.multiline = false;
        full_base_name_input_option.on_change = [this]()
        {
            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
            po->get_editable_info().set_full_base_name(_edit_tab__edit_full_base_name);
        };
        Component full_base_name_input = Input(full_base_name_input_option);
        Component full_base_name =
            Renderer(full_base_name_input,
                     [this, full_base_name_input]()
                     {
                         Element title = text("Full Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                         if (_file_list__selected_path_object.expired())
                         {
                             return vbox({title, text("No file selected")});
                         }

                         std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                         _edit_tab__edit_full_base_name = po->get_editable_info().get_full_base_name();

                         Element raw = text(po->get_raw_info().get_full_base_name()) | xflex;
                         Element edit = full_base_name_input->Render() | xflex;

                         return vbox({title, raw, edit});
                     });

        // === BASE NAME ===
        InputOption base_name_input_option = InputOption::Default();
        base_name_input_option.content = &_edit_tab__edit_base_name;
        base_name_input_option.multiline = false;
        base_name_input_option.on_change = [this]()
        {
            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
            po->get_editable_info().set_base_name(_edit_tab__edit_base_name);
        };
        Component base_name_input = Input(base_name_input_option);
        Component base_name = Renderer(base_name_input,
                                       [this, base_name_input]()
                                       {
                                           Element title =
                                               text("Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                           if (_file_list__selected_path_object.expired())
                                           {
                                               return vbox({title, text("No file selected")});
                                           }

                                           std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                                           _edit_tab__edit_base_name = po->get_editable_info().get_base_name();

                                           Element raw = text(po->get_raw_info().get_base_name()) | xflex;
                                           Element edit = base_name_input->Render() | xflex;

                                           return vbox({title, raw, edit});
                                       });

        // === NAME SECTION ===
        InputOption name_section_input_option = InputOption::Default();
        name_section_input_option.content = &_edit_tab__edit_name_section;
        name_section_input_option.multiline = false;
        name_section_input_option.on_change = [this]()
        {
            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
            po->get_editable_info().set_name_section(_edit_tab__edit_name_section);
        };
        Component name_section_input = Input(name_section_input_option);
        Component name_section =
            Renderer(name_section_input,
                     [this, name_section_input]()
                     {
                         Element title = text("Name Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                         if (_file_list__selected_path_object.expired())
                         {
                             return vbox({title, text("No file selected")});
                         }

                         std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                         _edit_tab__edit_name_section = po->get_editable_info().get_name_section();

                         Element raw = text(po->get_raw_info().get_name_section()) | xflex;
                         Element edit = name_section_input->Render() | xflex;

                         return vbox({title, raw, edit});
                     });

        // === TAG SECTION ===
        InputOption tag_section_input_option = InputOption::Default();
        tag_section_input_option.content = &_edit_tab__edit_tag_section;
        tag_section_input_option.multiline = false;
        tag_section_input_option.on_change = [this]()
        {
            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
            po->get_editable_info().set_tag_section(_edit_tab__edit_tag_section);
        };
        Component tag_section_input = Input(tag_section_input_option);
        Component tag_section = Renderer(tag_section_input,
                                         [this, tag_section_input]()
                                         {
                                             Element title =
                                                 text("Tag Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                             if (_file_list__selected_path_object.expired())
                                             {
                                                 return vbox({title, text("No file selected")});
                                             }

                                             std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                                             _edit_tab__edit_tag_section = po->get_editable_info().get_tag_section();

                                             Element raw = text(po->get_raw_info().get_tag_section()) | xflex;
                                             Element edit = tag_section_input->Render() | xflex;

                                             return vbox({title, raw, edit});
                                         });

        // === EXTENSION ===
        InputOption extension_input_option = InputOption::Default();
        extension_input_option.content = &_edit_tab__edit_extension;
        extension_input_option.multiline = false;
        extension_input_option.on_change = [this]()
        {
            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
            po->get_editable_info().set_extension(_edit_tab__edit_extension);
        };
        Component extension_input = Input(extension_input_option);
        Component extension = Renderer(extension_input,
                                       [this, extension_input]()
                                       {
                                           Element title =
                                               text("Extension:") | bgcolor(Color::GrayLight) | color(Color::Black);

                                           if (_file_list__selected_path_object.expired())
                                           {
                                               return vbox({title, text("No file selected")});
                                           }

                                           std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

                                           _edit_tab__edit_extension = po->get_editable_info().get_extension();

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
                if (_file_list__selected_path_object.expired())
                {
                    return;
                }

                const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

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
                if (_file_list__selected_path_object.expired())
                {
                    return;
                }

                std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();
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
                _file_list__selected_index = (_file_list__selected_index + 1) % _file_list__entries.size();
                if (_file_list__selected_index < _file_list__filtered_path_objects.size())
                {
                    _file_list__selected_path_object = _file_list__filtered_path_objects[_file_list__selected_index];
                }
                else
                {
                    _file_list__selected_path_object = {};
                }
            },
            ButtonOption::Ascii());

        Component previous = Button(
            "Previous",
            [this]()
            {
                --_file_list__selected_index;
                if (_file_list__selected_index < 0)
                {
                    _file_list__selected_index = _file_list__entries.size() - 1;
                    if (_file_list__selected_index < 0)
                    {
                        _file_list__selected_index = 0;
                    }
                }

                if (_file_list__selected_index < _file_list__filtered_path_objects.size())
                {
                    _file_list__selected_path_object = _file_list__filtered_path_objects[_file_list__selected_index];
                }
                else
                {
                    _file_list__selected_path_object = {};
                }
            },
            ButtonOption::Ascii());

        return Container::Horizontal({Container::Vertical({apply, apply_all}),
                                      Container::Vertical({discard, discard_all}),
                                      Container::Vertical({next, previous})}) |
               borderLight | xflex;
    }();

    Component edit_tab_cmd = [this]()
    {
        Component front_cmd = Input(&_edit_tab__cmd_front, "No front cmd");
        Component insert_toggle = Toggle(ConstStringListRef({"None", "Raw", "Edited"}), &_edit_tab__cmd_insert_toggle);
        Component back_cmd = Input(&_edit_tab__cmd_back, "No back cmd");

        Component cmd = Renderer(
            [this]()
            {
                const std::string insert_str = [this]() -> std::string
                {
                    if (_file_list__selected_path_object.expired())
                    {
                        return "";
                    }

                    switch (_edit_tab__cmd_insert_toggle)
                    {
                    case 0:
                        return "";
                    case 1:
                        return _file_list__selected_path_object.lock()->get_raw_path().string();
                    case 2:
                        return _file_list__selected_path_object.lock()->get_edited_path().string();
                    default:
                        return "";
                    }
                }();

                _edit_tab__cmd_full_cmd = _edit_tab__cmd_front + insert_str + _edit_tab__cmd_back;
                return text(_edit_tab__cmd_full_cmd);
            });

        Component run_button = Button(
            "Run",
            [this]()
            {
                int result = std::system(_edit_tab__cmd_full_cmd.c_str());
                _logs.emplace_back("run cmd: " + _edit_tab__cmd_full_cmd + ": \nresult: " + std::to_string(result));
            },
            ButtonOption::Ascii());

        return Container::Vertical({front_cmd, insert_toggle, back_cmd, Renderer([]() { return separator(); }),
                                    Container::Horizontal({cmd | xflex, run_button})}) |
               borderLight | xflex;
    }();

    Component edit_tab_flow = Container::Vertical({edit_tab_edit, edit_tab_buttons, edit_tab_cmd});

    Component edit_tab_flow_interactive = [this, edit_tab_flow]()
    {
        Component edit_tab_flow_hoverable = Hoverable(edit_tab_flow,
                                                      [this, edit_tab_flow](bool hovered)
                                                      {
                                                          _edit_tab__flow_hovered = hovered;
                                                          if (hovered)
                                                          {
                                                              edit_tab_flow->TakeFocus();
                                                          }
                                                      });

        Component edit_tab_flow_scroll =
            Renderer(edit_tab_flow_hoverable,
                     [this, edit_tab_flow_hoverable]()
                     {
                         return edit_tab_flow_hoverable->Render() | xflex |
                                focusPositionRelative(0, _edit_tab__flow_focus_pos_relative) | vscroll_indicator |
                                yframe;
                     });

        Component edit_tab_flow_interactive = CatchEvent(
            edit_tab_flow_scroll,
            [this](Event event)
            {
                if (!_edit_tab__flow_hovered)
                {
                    return false;
                }

                if (event.is_mouse() && event.mouse().motion == Mouse::Motion::Pressed)
                {
                    if (event.mouse().button == Mouse::WheelUp)
                    {
                        _edit_tab__flow_focus_pos_relative = std::clamp(
                            _edit_tab__flow_focus_pos_relative - (_edit_tab__flow_scroll_speed * 0.1f), 0.f, 1.f);
                        return true;
                    }
                    else if (event.mouse().button == Mouse::WheelDown)
                    {
                        _edit_tab__flow_focus_pos_relative = std::clamp(
                            _edit_tab__flow_focus_pos_relative + (_edit_tab__flow_scroll_speed * 0.1f), 0.f, 1.f);
                        return true;
                    }
                }

                return false;
            });

        return edit_tab_flow_interactive;
    }();

    Component edit_tag_tags_filter = [this]()
    {
        InputOption filter_input_option = InputOption::Default();
        filter_input_option.multiline = false;
        filter_input_option.on_enter = [this]()
        {
            if (_edit_tab__tags_filter_str.empty())
            {
                return;
            }

            if (_file_list__selected_path_object.expired())
            {
                return;
            }

            _file_list__selected_path_object.lock()->get_editable_info().add_tag(_edit_tab__tags_filter_str);
            _edit_tab__tags_filter_str = "";
        };

        Component filter_input = Input(&_edit_tab__tags_filter_str, "Enter to set filter", filter_input_option);

        Component filter_clear_button =
            Button("X", [this]() { _edit_tab__tags_filter_str = ""; }, ButtonOption::Ascii());

        Component add_button = Button(
            "+",
            [this]()
            {
                if (_edit_tab__tags_filter_str.empty())
                {
                    return;
                }

                if (_file_list__selected_path_object.expired())
                {
                    return;
                }

                _file_list__selected_path_object.lock()->get_editable_info().add_tag(_edit_tab__tags_filter_str);
            },
            ButtonOption::Ascii());

        Component remove_button = Button(
            "-",
            [this]()
            {
                if (_edit_tab__tags_filter_str.empty())
                {
                    return;
                }

                if (_file_list__selected_path_object.expired())
                {
                    return;
                }

                _file_list__selected_path_object.lock()->get_editable_info().remove_tag(_edit_tab__tags_filter_str);
            },
            ButtonOption::Ascii());

        Component sort_toggle_a =
            Toggle(ConstStringListRef({"None", "A-Z", "Relevance"}), &_edit_tab__tags_filter_sort_toggle_index_a);
        Component sort_toggle_b =
            Toggle(ConstStringListRef({"Asc", "Desc"}), &_edit_tab__tags_filter_sort_toggle_index_b);

        return Container::Vertical(
                   {Container::Horizontal({filter_input | xflex, filter_clear_button, add_button, remove_button}),
                    sort_toggle_a, sort_toggle_b}) |
               borderLight | xflex;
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
                if (_file_list__selected_path_object.expired())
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

                if (!_edit_tab__tags_filter_str.empty())
                {
                    std::erase_if(filtered_tags,
                                  [this](const std::string& tag)
                                  {
                                      std::string lower_tag = tag;
                                      std::string lower_filter = _edit_tab__tags_filter_str;
                                      std::transform(lower_tag.begin(), lower_tag.end(), lower_tag.begin(),
                                                     [](unsigned char c) { return std::tolower(c); });
                                      std::transform(lower_filter.begin(), lower_filter.end(), lower_filter.begin(),
                                                     [](unsigned char c) { return std::tolower(c); });

                                      return lower_tag.find(lower_filter) == tag.npos;
                                  });
                }

                // === SORT TAGS ===
                std::vector<std::string> ordered_tags;
                ordered_tags.reserve(filtered_tags.size());
                ordered_tags.insert(ordered_tags.end(), filtered_tags.begin(), filtered_tags.end());

                if (_edit_tab__tags_filter_sort_toggle_index_a == 1) // A-Z
                {
                    if (_edit_tab__tags_filter_sort_toggle_index_b == 0)
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end());
                    }
                    else
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end(), std::greater<std::string>());
                    }
                }
                else if (_edit_tab__tags_filter_sort_toggle_index_a == 2) // Relevance
                {
                    const std::unordered_set<std::string>& current_selected_file_tags =
                        _file_list__selected_path_object.lock()->get_editable_info().get_tags();

                    // calc relevance
                    const std::unordered_map<std::string, size_t>& tag_relevance =
                        _path_object_collection->get_relevance_for_tags(current_selected_file_tags);

                    if (_edit_tab__tags_filter_sort_toggle_index_b == 0)
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end(),
                                  [&tag_relevance](const std::string& a, const std::string& b)
                                  {
                                      if (tag_relevance.contains(a) && tag_relevance.contains(b))
                                      {
                                          return tag_relevance.at(a) > tag_relevance.at(b);
                                      }
                                      else if (tag_relevance.contains(a))
                                      {
                                          return true;
                                      }
                                      else if (tag_relevance.contains(b))
                                      {
                                          return false;
                                      }
                                      else
                                      {
                                          return a < b;
                                      }
                                  });
                    }
                    else
                    {
                        std::sort(ordered_tags.begin(), ordered_tags.end(),
                                  [&tag_relevance](const std::string& a, const std::string& b)
                                  {
                                      if (tag_relevance.contains(a) && tag_relevance.contains(b))
                                      {
                                          return tag_relevance.at(a) < tag_relevance.at(b);
                                      }
                                      else if (tag_relevance.contains(a))
                                      {
                                          return false;
                                      }
                                      else if (tag_relevance.contains(b))
                                      {
                                          return true;
                                      }
                                      else
                                      {
                                          return a > b;
                                      }
                                  });
                    }
                }

                // === CREATE CHECK BOXES ===

                if (ordered_tags.empty())
                {
                    tag_vertical->Add(Renderer([this]() { return text("No tags"); }) | xflex);
                }
                else
                {
                    const std::shared_ptr<path_object> po = _file_list__selected_path_object.lock();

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
                }

                return tag_vertical->Render();
            });

        Component tag_editor_hoverable = Hoverable(tag_editor,
                                                   [this, tag_editor](bool hovered)
                                                   {
                                                       _edit_tab__tag_editor_hovered = hovered;
                                                       if (hovered)
                                                       {
                                                           tag_editor->TakeFocus();
                                                       }
                                                   });

        Component tag_editor_scroll = Renderer(
            tag_editor_hoverable,
            [this, tag_editor_hoverable, tag_vertical]()
            {
                return tag_editor_hoverable->Render() | xflex |
                       focusPositionRelative(0, tag_vertical->ChildCount() > 0
                                                    ? static_cast<float>(tag_vertical->ActiveChild()->Index()) /
                                                          static_cast<float>(tag_vertical->ChildCount())
                                                    : 0.f) |
                       vscroll_indicator | yframe;
            });

        return tag_editor_scroll;
    }();

    Component edit_tab_tags_with_filter =
        Container::Vertical({edit_tag_tags_filter | xflex, edit_tab_tags | flex}) | xflex;

#pragma endregion

    // === FILES TAB ===

#pragma region FILES_TAB

    Component files_tab = [this]()
    {
        InputOption files_input_option = InputOption::Default();
        files_input_option.placeholder = "Enter path here to add, one per line";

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

                _files_tab__path_input_str.clear();
            },
            ButtonOption::Ascii());

        Component remove_selected_button = Button(
            "Remove Selected",
            [this]()
            {
                if (_file_list__selected_path_object.expired())
                {
                    return;
                }

                _logs.emplace_back("remove path: " + _file_list__selected_path_object.lock()->get_raw_path().string());
                _path_object_collection->remove(_file_list__selected_path_object.lock());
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
            {files_input | xflex | size(ftxui::HEIGHT, ftxui::GREATER_THAN, _files_tab__path_input_min_height),
             Container::Vertical({add_button, remove_selected_button, remove_all_button}) | borderLight | xflex});
    }();

#pragma endregion

    // === COMBINE WIDGETS ===

#pragma region COMBINE_WIDGETS

    Component edit_tab =
        ResizableSplitRight(edit_tab_tags_with_filter, edit_tab_flow_interactive, &_edit_tab__tags_split_size);

    Component tabs = [this, edit_tab, files_tab]()
    {
        Component tab_toggle = Toggle(ConstStringListRef({"Edit", "Files"}), &_tabs__index);

        Component tab = Container::Tab({edit_tab | flex, files_tab | flex}, &_tabs__index);

        return Container::Vertical({tab_toggle, Renderer([]() { return separator(); }), tab}) | flex;
    }();

    Component workspace = ResizableSplitLeft(file_list_with_filter, tabs, &_file_list__split_size);

    // Component workspace_with_log_buffer = Container::Stacked({log_buffer, workspace});
    Component workspace_with_log_buffer = Modal(workspace, log_buffer, &_log_buffer__expanded);

    Component tui_root = Container::Vertical({workspace_with_log_buffer | flex, log_buffer_mini_with_clear_button});

#pragma endregion

    screen.Loop(tui_root);
}

} // namespace path_tag_editor