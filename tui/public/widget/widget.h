
#include "ftxui/component/component_base.hpp"

#include <functional>

namespace path_tag_editor
{

using namespace ftxui;

class widget
{
public:
    widget() = default;
    virtual ~widget() = default;

public:
    virtual Component build_widget() = 0;
};

} // namespace path_tag_editor