#include "path_tag_editor_tui/path_tag_editor_tui.h"
#include <iostream>

int main(int argc, char** argv)
{
    using namespace path_tag_editor;

    path_tag_editor_tui tui = path_tag_editor::path_tag_editor_tui();

    for (int i = 1; i < argc; i++)
    {
        tui.add_path(argv[i]);
    }

    tui.start_tui();

    return 0;
}