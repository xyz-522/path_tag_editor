#pragma once

#include "log_buffer/log_buffer_base.h"

namespace path_tag_editor
{

class log_buffer_list : public log_buffer_base
{
public:
    log_buffer_list();

public:
    virtual Component build_widget() override;

public:
    bool is_visible() const;
    void set_visible(bool visible);
    bool* get_mutable_visible_state();

    bool is_hovered() const;

    void set_scroll_speed(float scroll_speed);
    float get_scroll_speed() const;

    float get_focus_pos_relative() const;
    void set_focus_pos_relative(float focus_pos_relative);

protected:
    bool _is_visible;
    bool _is_hovered;
    float _scroll_speed;
    float _focus_pos_relative;
};

} // namespace path_tag_editor