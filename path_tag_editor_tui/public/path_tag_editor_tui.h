#pragma once

#include "widget/widget.h"

#include "log_buffer/log_buffer_list.h"
#include "log_buffer/log_buffer_mini.h"
#include <memory>

namespace path_tag_editor
{

class _path_tag_editor_tui_ : public widget
{
public:
    _path_tag_editor_tui_();

public:
    virtual Component build_widget() override;

public:
    void start_tui();

protected:
    std::shared_ptr<log_buffer_mini> _log_buffer_mini;
    std::shared_ptr<log_buffer_list> _log_buffer_list;
};

} // namespace path_tag_editor