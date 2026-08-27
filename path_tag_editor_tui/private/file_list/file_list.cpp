#include "file_list/file_list.h"
#include "ftxui/component/component.hpp"

namespace path_tag_editor
{

file_list::file_list()
    : _file_list_entries()
    , _selected_file_index(0)
    , _selected_path_object()
{
}


Component file_list::build_widget()
{
    Component filter = file_filter::build_widget();

    MenuOption file_list_menu_option = MenuOption::Vertical();
    file_list_menu_option.entries = &_file_list_entries;
    file_list_menu_option.selected = &_selected_file_index;
    file_list_menu_option.on_change = [this]()
    {
        if (_selected_file_index < _filtered_path_objects.size())
        {
            _selected_path_object = _filtered_path_objects[_selected_file_index];
        }
        else
        {
            _selected_path_object = {};
        }
    };

    Component file_list_menu = Menu(file_list_menu_option);

    Component file_list_menu_update = Renderer(
        file_list_menu,
        [this, file_list_menu]()
        {
            // === CREATE MENU ENTRIES ===
            _file_list_entries.clear();
            for (const std::weak_ptr<path_object>& po : _filtered_path_objects)
            {
                if (po.expired())
                {
                    _file_list_entries.emplace_back("INVALID");
                }
                else
                {
                    _file_list_entries.emplace_back(std::string(po.lock()->is_editable_info_dirty() ? "*" : "") +
                                                    po.lock()->get_raw_info().get_full_base_name());
                }
            }

            // === UPDATE SELECTED INDEX AND PATH OBJECT ===

            // perfer select the same path object after refresh
            bool same_path_object_found = false;
            if (!_selected_path_object.expired())
            {
                for (size_t i = 0; i < _filtered_path_objects.size(); ++i)
                {
                    if (_filtered_path_objects[i].expired())
                    {
                        continue;
                    }

                    if (_filtered_path_objects[i].lock() == _selected_path_object.lock())
                    {
                        _selected_file_index = i;
                        same_path_object_found = true;
                        break;
                    }
                }
            }

            if (!same_path_object_found)
            {
                if (_selected_file_index >= _file_list_entries.size())
                {
                    _selected_file_index = _file_list_entries.size() - 1 < 0 ? 0 : _file_list_entries.size() - 1;
                }
            }

            if (_selected_file_index < _filtered_path_objects.size())
            {
                _selected_path_object = _filtered_path_objects[_selected_file_index];
            }
            else
            {
                _selected_path_object = {};
            }

            return file_list_menu->Render();
        });

    Component file_list_menu_scroll =
        Renderer(file_list_menu_update,
                 [this, file_list_menu_update]()
                 {
                     return file_list_menu_update->Render() | flex |
                            focusPositionRelative(0, _file_list_entries.size() > 0
                                                         ? static_cast<float>(_selected_file_index) /
                                                               static_cast<float>(_file_list_entries.size())
                                                         : 0.f) |
                            vscroll_indicator | yframe;
                 });

    Component file_list_with_filter = Container::Vertical({filter, file_list_menu_scroll});

    return file_list_with_filter;
}


std::vector<std::string> file_list::get_file_list_entries() const
{
    return _file_list_entries;
}

int file_list::get_selected_file_index() const
{
    return _selected_file_index;
}

std::weak_ptr<path_object> file_list::get_selected_path_object() const
{
    return _selected_path_object;
}


void file_list::select_next()
{
    _selected_file_index = (_selected_file_index + 1) % _file_list_entries.size();
    if (_selected_file_index < _filtered_path_objects.size())
    {
        _selected_path_object = _filtered_path_objects[_selected_file_index];
    }
    else
    {
        _selected_path_object = {};
    }
}

void file_list::select_previous()
{
    --_selected_file_index;
    if (_selected_file_index < 0)
    {
        _selected_file_index = _file_list_entries.size() - 1;
        if (_selected_file_index < 0)
        {
            _selected_file_index = 0;
        }
    }

    if (_selected_file_index < _filtered_path_objects.size())
    {
        _selected_path_object = _filtered_path_objects[_selected_file_index];
    }
    else
    {
        _selected_path_object = {};
    }
}

} // namespace path_tag_editor