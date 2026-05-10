#include "path_object.h"
#include "path_object_collection.h"
#include "path_tag_editor_tui/path_tag_editor_tui.h"
#include <iostream>
#include <memory>
#include <vector>

int main()
{
    using namespace path_tag_editor;

    std::cout << "Hello, World!" << std::endl;

    auto tui = path_tag_editor::path_tag_editor_tui();
    tui.start_tui();


    return 0;
}