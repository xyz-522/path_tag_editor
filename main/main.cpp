#include <iostream>
#include "path_tag_editor_tui/path_tag_editor_tui.h"

int main()
{
    std::cout << "Hello, World!" << std::endl;
    
    auto tui = path_tag_editor::path_tag_editor_tui();
    tui.test();

    return 0;
}