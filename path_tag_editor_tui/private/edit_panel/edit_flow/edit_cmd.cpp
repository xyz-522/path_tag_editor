#include "edit_panel/edit_flow/edit_cmd.h"
#include "ftxui/component/component.hpp"

namespace path_tag_editor
{

edit_cmd::edit_cmd()
    : _cmd_front("start ")
    , _cmd_insert_type_toggle(1)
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
    Component insert_type_toggle = Toggle(ConstStringListRef({
                                              "Raw",
                                              "Edited",
                                          }),
                                          &_cmd_insert_type_toggle);
    Component back_cmd = Input(&_cmd_back, "No back cmd");

    Component cmd = Renderer(
        [this]()
        {
            const std::string insert_str = [this]() -> std::string
            {
                switch (_cmd_insert_filter_toggle)
                {
                case 0: // None
                    return "";
                case 1: // Selected
                {
                    if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                    {
                        return "";
                    }

                    switch (_cmd_insert_type_toggle)
                    {
                    case 0: // Raw
                        return get_file_list()->get_selected_path_object().lock()->get_raw_path().string();
                    case 1: // Edited
                        return get_file_list()->get_selected_path_object().lock()->get_edited_path().string();
                    default:
                        return "";
                    }
                }
                case 2: // All
                {
                    if (!get_file_list() || !get_file_list()->get_path_object_collection())
                    {
                        return "";
                    }

                    const std::unordered_set<std::shared_ptr<path_object>>& path_objects =
                        get_file_list()->get_path_object_collection()->get_path_objects();

                    switch (_cmd_insert_type_toggle)
                    {
                    case 0: // Raw
                    {
                        std::string result = "";
                        for (const std::shared_ptr<path_object>& po : path_objects)
                        {
                            result += po->get_raw_path().string() + " ";
                        }
                        return result;
                    }
                    case 1: // Edited
                    {
                        std::string result = "";
                        for (const std::shared_ptr<path_object>& po : path_objects)
                        {
                            result += po->get_edited_path().string() + " ";
                        }
                        return result;
                    }
                    default:
                        return "";
                    }
                }
                case 3: // Filtered
                {
                    if (!get_file_list())
                    {
                        return "";
                    }

                    const std::vector<std::weak_ptr<path_object>>& filtered_path_objects =
                        get_file_list()->get_filtered_path_objects();

                    switch (_cmd_insert_type_toggle)
                    {
                    case 0: // Raw
                    {
                        std::string result = "";
                        for (const std::weak_ptr<path_object>& po : filtered_path_objects)
                        {
                            if (!po.expired())
                            {
                                result += po.lock()->get_raw_path().string() + " ";
                            }
                        }
                        return result;
                    }
                    case 1: // Edited
                    {
                        std::string result = "";
                        for (const std::weak_ptr<path_object>& po : filtered_path_objects)
                        {
                            if (!po.expired())
                            {
                                result += po.lock()->get_edited_path().string() + " ";
                            }
                        }
                        return result;
                    }
                    default:
                        return "";
                    }
                }
                default:
                    return "";
                }
            }();

            _cmd_full = _cmd_front + insert_str + _cmd_back;

            switch (_cmd_insert_filter_toggle)
            {
            case 0: // None
                _cmd_display = _cmd_full;
                break;
            case 1: // Selected
                _cmd_display = _cmd_full;
                break;
            case 2: // All
                _cmd_display = _cmd_front + "{All}" + _cmd_back;
                break;
            case 3: // Filtered
                _cmd_display = _cmd_front + "{All Filtered}" + _cmd_back;
                break;
            default:
                _cmd_display = _cmd_full;
                break;
            }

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

    return Container::Vertical({front_cmd, insert_filter_toggle, insert_type_toggle, back_cmd, Renderer([]() { return separator(); }),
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