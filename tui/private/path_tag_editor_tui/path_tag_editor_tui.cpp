#include "path_tag_editor_tui/path_tag_editor_tui.h"

#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/screen.hpp"

#include <iostream>

namespace path_tag_editor
{

void path_tag_editor_tui::test()
{
    using namespace ftxui;

    Element document = hbox({
        text("left") | border,
        text("middle") | border | flex,
        text("right") | border,
    });

    auto screen = Screen::Create(Dimension::Full(), Dimension::Fit(document));
    Render(screen, document);
    screen.Print();
}

} // namespace path_tag_editor