#include "edit_panel/edit_flow/edit_cmd_auto_run.h"
#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"

namespace path_tag_editor
{

edit_cmd_auto_run::edit_cmd_auto_run()
    : _cmd_front("start vlc --one-instance ")
    , _cmd_insert_type_toggle(1)
    , _cmd_back("")
    , _cmd_full("")
    , _auto_run_on_selected_changed(false)
    , _auto_run_only_on_valid_selection(true)
    , _last_selected_path_object()
{
}

Component edit_cmd_auto_run::build_widget()
{
    Component front_cmd = Input(&_cmd_front, "No front cmd");
    Component insert_type_toggle = Toggle(ConstStringListRef({
                                              "None",
                                              "Raw",
                                              "Edited",
                                          }),
                                          &_cmd_insert_type_toggle);
    Component back_cmd = Input(&_cmd_back, "No back cmd");

    Component cmd = Renderer(
        [this]()
        {
            update_cmd();
            return text(_cmd_full);
        });

    Component auto_run_check_box =
        Checkbox("Auto Run On Selected Changed", &_auto_run_on_selected_changed, CheckboxOption::Simple());

    Component only_auto_run_on_valid_selection_check_box =
        Checkbox("Auto Run Only On Valid Selection", &_auto_run_only_on_valid_selection, CheckboxOption::Simple());

    Component run_button = Button(
        "Manual Run",
        [this]()
        {
            int result = std::system(_cmd_full.c_str());
            log_if_buffer_valid("run cmd: " + _cmd_full + ": \nresult: " + std::to_string(result));
        },
        ButtonOption::Ascii());

    Component layout =
        Container::Vertical({front_cmd, insert_type_toggle, back_cmd, Renderer([]() { return separator(); }),
                             Container::Horizontal({cmd | xflex, run_button}),
                             Container::Horizontal({Renderer([]() { return filler(); }), auto_run_check_box}),
                             Container::Horizontal(
                                 {Renderer([]() { return filler(); }), only_auto_run_on_valid_selection_check_box})}) |
        borderLight | xflex;

    Component auto_run = Renderer(
        layout,
        [this, layout]()
        {
            if (_auto_run_on_selected_changed)
            {
                if (get_file_list())
                {
                    if (get_file_list()->get_selected_path_object().lock() != _last_selected_path_object.lock())
                    {
                        if (!_auto_run_only_on_valid_selection ||
                            !get_file_list()->get_selected_path_object().expired())
                        {
                            update_cmd();
                            int result = std::system(_cmd_full.c_str());
                            log_if_buffer_valid("run cmd: " + _cmd_full + ": \nresult: " + std::to_string(result));
                        }
                    }
                }
            }

            _last_selected_path_object =
                get_file_list() ? get_file_list()->get_selected_path_object() : std::weak_ptr<path_object>();

            return layout->Render();
        });

    return auto_run;
}


const std::string& edit_cmd_auto_run::get_front_cmd() const
{
    return _cmd_front;
}

void edit_cmd_auto_run::set_front_cmd(const std::string& cmd)
{
    _cmd_front = cmd;
}


const std::string& edit_cmd_auto_run::get_back_cmd() const
{
    return _cmd_back;
}

void edit_cmd_auto_run::set_back_cmd(const std::string& cmd)
{
    _cmd_back = cmd;
}


const std::string& edit_cmd_auto_run::get_full_cmd() const
{
    return _cmd_full;
}


void edit_cmd_auto_run::update_cmd()
{
                const std::string insert_str = [this]() -> std::string
            {
                if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                {
                    return "";
                }

                switch (_cmd_insert_type_toggle)
                {
                case 0: // None
                    return "";
                case 1: // Raw
                    return get_file_list()->get_selected_path_object().lock()->get_raw_path().string();
                case 2: // Edited
                    return get_file_list()->get_selected_path_object().lock()->get_edited_path().string();
                default:
                    return "";
                }
            }();

            _cmd_full = _cmd_front + insert_str + _cmd_back;
    }

} // namespace path_tag_editor