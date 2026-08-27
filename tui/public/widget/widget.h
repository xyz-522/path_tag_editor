
#pragma once

#include "ftxui/component/component_base.hpp"
#include "advanced_shared_from_this.h"

#include <memory>


namespace path_tag_editor
{

using namespace ftxui;

class widget : public std::enable_shared_from_this<widget>
{
public:
    widget() = default;
    virtual ~widget() = default;

public:
    virtual Component build_widget() = 0;
};

} // namespace path_tag_editor