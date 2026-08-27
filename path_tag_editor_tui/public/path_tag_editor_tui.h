#pragma once

#include "path_object_collection.h"
#include "widget/widget.h"

#include "log_buffer/log_buffer_list.h"
#include "log_buffer/log_buffer_mini.h"
#include "file_list/file_list.h"
#include "edit_panel/edit_panel.h"

#include <filesystem>
#include <memory>

namespace path_tag_editor
{

class _path_tag_editor_tui_ : public widget
{
public:
    _path_tag_editor_tui_();

public:
    

public:
    virtual Component build_widget() override;

public:
    void add_path(const std::filesystem::path& path);
    void start_tui();

protected:
    std::shared_ptr<path_object_collection> _path_object_collection;

protected:
    std::shared_ptr<log_buffer_mini> _log_buffer_mini;
    std::shared_ptr<log_buffer_list> _log_buffer_list;
    std::shared_ptr<file_list> _file_list;
    std::shared_ptr<edit_panel> _edit_panel;

protected:
    int _file_list_split_size;
    int _workspace_tab_index;
};

} // namespace path_tag_editor