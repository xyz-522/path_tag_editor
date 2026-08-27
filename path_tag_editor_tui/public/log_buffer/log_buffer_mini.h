#pragma once

#include "log_buffer/log_buffer_base.h"

namespace path_tag_editor
{

class log_buffer_mini : public log_buffer_base
{
public:
    virtual Component build_widget() override;
};

} // namespace path_tag_editor