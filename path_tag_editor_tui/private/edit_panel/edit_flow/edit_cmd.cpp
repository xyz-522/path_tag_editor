#include "edit_panel/edit_flow/edit_cmd.h"
#include "ftxui/component/component.hpp"
#include "path_object.h"
#include <unordered_set>

namespace path_tag_editor
{

edit_cmd::edit_cmd()
    : _cmd_front("start ")
    , _cmd_insert_filter_toggle(1)
    , _cmd_insert_dirty_toggle(0)
    , _cmd_insert_type_toggle(0)
    , _cmd_back("")
    , _cmd_full("")
    , _cmd_display("")
{
}

Component edit_cmd::build_widget()
{
    Component front_cmd = Input(&_cmd_front, "No front cmd");
    Component insert_filter_toggle =
        Toggle(ConstStringListRef({"None", "Selected", "All", "Filtered"}), &_cmd_insert_filter_toggle);
    Component insert_dirty_toggle = Toggle(ConstStringListRef({"All", "Dirty", "Clean"}), &_cmd_insert_dirty_toggle);
    Component insert_type_toggle = Toggle(ConstStringListRef({
                                              "Raw",
                                              "Edited",
                                          }),
                                          &_cmd_insert_type_toggle);
    Component back_cmd = Input(&_cmd_back, "No back cmd");

    Component cmd = Renderer(
        [this]()
        {
            const auto get_insert_str = [this](std::string& insert_str, std::string& insert_display_str)
            {
                insert_str.clear();
                insert_display_str.clear();

                std::unordered_set<std::shared_ptr<path_object>> path_objects_to_insert;
                std::string display_str_abbv;

                switch (_cmd_insert_filter_toggle) // Filter
                {
                case 0: // None
                    display_str_abbv += "None";
                    break;

                case 1: // Selected
                    if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                    {
                        break;
                    }

                    path_objects_to_insert.emplace(get_file_list()->get_selected_path_object());

                    display_str_abbv += "Selected";

                    break;

                case 2: // All
                    if (!get_file_list() || !get_file_list()->get_path_object_collection())
                    {
                        break;
                    }

                    path_objects_to_insert = get_file_list()->get_path_object_collection()->get_path_objects();

                    display_str_abbv += "All";

                    break;

                case 3: // Filtered
                    if (!get_file_list())
                    {
                        break;
                    }

                    for (const std::weak_ptr<path_object>& po : get_file_list()->get_filtered_path_objects())
                    {
                        if (!po.expired())
                        {
                            path_objects_to_insert.emplace(po);
                        }
                    }

                    display_str_abbv += "Filtered";

                    break;

                default:
                    break;
                }

                switch (_cmd_insert_dirty_toggle) // Dirty
                {
                case 0: // All
                    display_str_abbv += " All";
                    break;
                case 1: // Dirty
                    std::erase_if(path_objects_to_insert,
                                  [](const std::shared_ptr<path_object>& po) { return !po->is_editable_info_dirty(); });

                    display_str_abbv += " Dirty";
                    break;
                case 2: // Clean
                    std::erase_if(path_objects_to_insert,
                                  [](const std::shared_ptr<path_object>& po) { return po->is_editable_info_dirty(); });

                    display_str_abbv += " Clean";
                    break;
                default:
                    break;
                }

                switch (_cmd_insert_type_toggle) // Type
                {
                case 0: // Raw
                    for (const std::shared_ptr<path_object>& po : path_objects_to_insert)
                    {
                        insert_str += po->get_raw_path().string() + " ";
                    }

                    display_str_abbv += " Raw";
                    break;
                case 1: // Edited
                    for (const std::shared_ptr<path_object>& po : path_objects_to_insert)
                    {
                        insert_str += po->get_edited_path().string() + " ";
                    }

                    display_str_abbv += " Edited";
                    break;
                default:
                    break;
                }

                // determine display str
                if (path_objects_to_insert.empty())
                {
                    insert_display_str.clear();
                }
                else if (path_objects_to_insert.size() == 1)
                {
                    switch (_cmd_insert_type_toggle)
                    {
                    case 0: // Raw
                        insert_display_str = path_objects_to_insert.begin()->get()->get_raw_path().string();
                    case 1: // Edited
                        insert_display_str = path_objects_to_insert.begin()->get()->get_edited_path().string();
                    default:
                        break;
                    }
                }
                else
                {
                    insert_display_str = "{ " + display_str_abbv + " }";
                }
            };

            std::string insert_str, insert_display_str;
            get_insert_str(insert_str, insert_display_str);

            _cmd_full = _cmd_front + insert_str + _cmd_back;
            _cmd_display = _cmd_front + insert_display_str + _cmd_back;

            return text(_cmd_display);
        });

    Component run_button = Button(
        "Run",
        [this]()
        {
            int result = std::system(_cmd_full.c_str());
            log_if_buffer_valid("run cmd: " + _cmd_full + ": \nresult: " + std::to_string(result));
        },
        ButtonOption::Ascii());

    return Container::Vertical({front_cmd, insert_filter_toggle, insert_dirty_toggle, insert_type_toggle, back_cmd,
                                Renderer([]() { return separator(); }),
                                Container::Horizontal({cmd | xflex, run_button})}) |
           borderLight | xflex;
}


const std::string& path_tag_editor::edit_cmd::get_front_cmd() const
{
    return _cmd_front;
}

void path_tag_editor::edit_cmd::set_front_cmd(const std::string& cmd)
{
    _cmd_front = cmd;
}


const std::string& path_tag_editor::edit_cmd::get_back_cmd() const
{
    return _cmd_back;
}

void path_tag_editor::edit_cmd::set_back_cmd(const std::string& cmd)
{
    _cmd_back = cmd;
}


const std::string& path_tag_editor::edit_cmd::get_full_cmd() const
{
    return _cmd_full;
}

const std::string& path_tag_editor::edit_cmd::get_cmd_display() const
{
    return _cmd_display;
}

} // namespace path_tag_editor