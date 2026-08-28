#include "edit_panel/edit_flow/edit_flow.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/component/mouse.hpp"


namespace path_tag_editor
{

edit_flow::edit_flow()
    : _edit_flow_hovered(false)
    , _edit_flow_scroll_speed(5.0f)
    , _edit_flow_focus_pos_relative(0.0f)
{
    _file_info_editor = std::make_shared<edit_info>();
    _edit_buttons = std::make_shared<edit_buttons>();
    _edit_cmd = std::make_shared<edit_cmd>();
    _edit_cmd_auto_run = std::make_shared<edit_cmd_auto_run>();
    _edit_file = std::make_shared<edit_file>();
}

void edit_flow::set_file_list(const std::shared_ptr<file_list>& file_list)
{
    edit_panel_base::set_file_list(file_list);

    _file_info_editor->set_file_list(file_list);
    _edit_buttons->set_file_list(file_list);
    _edit_cmd->set_file_list(file_list);
    _edit_cmd_auto_run->set_file_list(file_list);
    _edit_file->set_file_list(file_list);
}

void edit_flow::set_log_buffer(const std::shared_ptr<log_buffer_base>& log_buffer)
{
    edit_panel_base::set_log_buffer(log_buffer);

    _file_info_editor->set_log_buffer(log_buffer);
    _edit_buttons->set_log_buffer(log_buffer);
    _edit_cmd->set_log_buffer(log_buffer);
    _edit_cmd_auto_run->set_log_buffer(log_buffer);
    _edit_file->set_log_buffer(log_buffer);
}

Component edit_flow::build_widget()
{
    Component edit_flow = Container::Vertical({_file_info_editor->build_widget(), _edit_buttons->build_widget(),
                                               _edit_cmd->build_widget(), _edit_cmd_auto_run->build_widget(),
                                               _edit_file->build_widget()});

    Component edit_flow_hoverable = Hoverable(edit_flow,
                                              [this, edit_flow](bool hovered)
                                              {
                                                  _edit_flow_hovered = hovered;
                                                  if (hovered)
                                                  {
                                                      edit_flow->TakeFocus();
                                                  }
                                              });

    Component edit_flow_hoverable_interactive = CatchEvent(
        edit_flow_hoverable,
        [this](Event event)
        {
            if (!_edit_flow_hovered)
            {
                return false;
            }

            if (event.is_mouse() && event.mouse().motion == Mouse::Motion::Pressed)
            {
                if (event.mouse().button == Mouse::WheelUp)
                {
                    _edit_flow_focus_pos_relative =
                        std::clamp(_edit_flow_focus_pos_relative - (_edit_flow_scroll_speed * 0.1f), 0.f, 1.f);
                    return true;
                }
                else if (event.mouse().button == Mouse::WheelDown)
                {
                    _edit_flow_focus_pos_relative =
                        std::clamp(_edit_flow_focus_pos_relative + (_edit_flow_scroll_speed * 0.1f), 0.f, 1.f);
                    return true;
                }
            }

            return false;
        });
    Component edit_flow_hoverable_interactive_scroll =
        Renderer(edit_flow_hoverable_interactive,
                 [this, edit_flow_hoverable]()
                 {
                     return edit_flow_hoverable->Render() | focusPositionRelative(0, _edit_flow_focus_pos_relative) |
                            vscroll_indicator | yframe | flex;
                 });


    return edit_flow_hoverable_interactive_scroll;
}

} // namespace path_tag_editor