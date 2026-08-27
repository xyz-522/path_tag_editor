#pragma once

#include "log_buffer/log_buffer_base.h"

namespace path_tag_editor
{

class log_buffer_mini : public log_buffer_base
{
public:
    using delegate_on_buffer_clicked = std::function<void(const std::shared_ptr<log_buffer_mini>&)>;

public:
    log_buffer_mini();

public:
    virtual Component build_widget() override;

public:
    bool is_hovered() const;
    void on_buffer_clicked(const delegate_on_buffer_clicked& delegate);

protected:
    bool _is_hovered;
    delegate_on_buffer_clicked _on_buffer_clicked;
};


class log_buffer_mini_with_clear_button : public log_buffer_mini
{
public:
    log_buffer_mini_with_clear_button();

public:
    virtual Component build_widget() override;

public:
    bool is_clear_button_hovered() const;

    protected:
    bool _is_clear_button_hovered;
};

} // namespace path_tag_editor