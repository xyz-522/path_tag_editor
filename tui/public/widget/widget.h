
#pragma once

#include "ftxui/component/component_base.hpp"
#include <memory>


namespace path_tag_editor
{

using namespace ftxui;

template <typename Derived>
class widget : public std::enable_shared_from_this<Derived>
{
public:
    widget() = default;
    virtual ~widget() = default;

public:
    virtual Component build_widget() = 0;
};

} // namespace path_tag_editor