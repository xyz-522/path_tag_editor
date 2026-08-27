#include "log_buffer/log_buffer_mini.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/event.hpp"
#include "ftxui/component/mouse.hpp"

namespace path_tag_editor
{

#pragma region log_buffer_mini

log_buffer_mini::log_buffer_mini() : _is_hovered(false), log_buffer_base()
{
}

Component log_buffer_mini::build_widget()
{
    // === BUFFER ===
    Component log_buffer_mini = Renderer(
        [this]()
        {
            return text(_logs.empty() ? "" : std::to_string(_logs.size() - 1) + " | " + _logs.back()) | borderLight |
                   xflex;
        });

    Component log_buffer_mini_hoverable = Hoverable(log_buffer_mini, [this](bool hovered) { _is_hovered = hovered; });

    Component log_buffer_mini_clickable = CatchEvent(log_buffer_mini_hoverable,
                                                     [this](Event event)
                                                     {
                                                         if (!is_hovered())
                                                         {
                                                             return false;
                                                         }

                                                         if (event.is_mouse() && event.mouse().motion == Mouse::Pressed)
                                                         {
                                                             if (_on_buffer_clicked)
                                                             {
                                                                 _on_buffer_clicked(shared_from_this_auto_cast(this));
                                                             }
                                                             return true;
                                                         }
                                                         return false;
                                                     });
    return log_buffer_mini_clickable;
}

bool log_buffer_mini::is_hovered() const
{
    return _is_hovered;
}

void log_buffer_mini::on_buffer_clicked(const delegate_on_buffer_clicked& delegate)
{
    _on_buffer_clicked = delegate;
}

#pragma endregion

#pragma region log_buffer_mini_with_clear_button

log_buffer_mini_with_clear_button::log_buffer_mini_with_clear_button() : _is_clear_button_hovered(false)
{
}

Component log_buffer_mini_with_clear_button::build_widget()
{
    Component log_buffer_mini = log_buffer_mini::build_widget();

    Component clear_button = Renderer([]() { return text("Clear Logs") | borderLight; });

    Component clear_button_hoverable =
        Hoverable(clear_button, [this](bool hovered) { _is_clear_button_hovered = hovered; });

    Component clear_button_clickable = CatchEvent(clear_button_hoverable,
                                                  [this](Event event)
                                                  {
                                                      if (!is_clear_button_hovered())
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

    Component log_buffer_mini_with_clear_button = Container::Horizontal({log_buffer_mini, clear_button_clickable});

    return log_buffer_mini_with_clear_button;
}

bool log_buffer_mini_with_clear_button::is_clear_button_hovered() const
{
    return _is_clear_button_hovered;
}

#pragma endregion

} // namespace path_tag_editor