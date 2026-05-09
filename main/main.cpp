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
    tui.test();

    path_object_collection path_object_collection;
    path_object_collection.add_path("E:/Download__NOSYNC_NOBACKUP/spade__tag_s.jpg");

    std::vector<std::weak_ptr<path_object>> filtered_path_objects = path_object_collection.filter_path_objects();
    std::shared_ptr<path_object> path_object = filtered_path_objects[0].lock();

    std::cout << "is dirty: " << path_object->is_editable_info_dirty() << std::endl;
    std::cout << "raw info: " << path_object->get_raw_info().get_base_name() << "\n"
              << path_object->get_raw_info().get_extension() << "\n"
              << path_object->get_raw_info().get_name_section() << "\n"
              << path_object->get_raw_info().get_tag_section() << "\n\n";

    path_object->get_editable_info().set_tag_section("123_456");

    std::cout << "editable info: " << path_object->get_editable_info().get_base_name() << "\n"
              << path_object->get_editable_info().get_extension() << "\n"
              << path_object->get_editable_info().get_name_section() << "\n"
              << path_object->get_editable_info().get_tag_section() << "\n\n";

    std::cout << "is dirty: " << path_object->is_editable_info_dirty() << std::endl;

    path_object->apply_editable_info();

    std::cout << "is dirty: " << path_object->is_editable_info_dirty() << std::endl;


    return 0;
}