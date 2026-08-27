#include "edit_panel/file_info_editor.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "path_object.h"
#include <memory>


namespace path_tag_editor
{

file_info_editor::file_info_editor()
    : _edit_full_base_name("")
    , _edit_base_name("")
    , _edit_name_section("")
    , _edit_tag_section("")
    , _edit_extension("")
{
}

Component file_info_editor::build_widget()
{
    // === DIRTY ===
    Component dirty = Renderer(
        [this]()
        {
            Element title = text("Dirty:") | bgcolor(Color::GrayLight) | color(Color::Black);

            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return vbox({title, text("No file selected")});
            }

            const std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

            Element dirty = text(po->is_editable_info_dirty() ? "TRUE" : "FALSE") | xflex;

            return vbox({title, dirty});
        });

    // === PATH ===
    Component path = Renderer(
        [this]()
        {
            Element title = text("Path:") | bgcolor(Color::GrayLight) | color(Color::Black);

            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return vbox({title, text("No file selected")});
            }

            const std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

            Element raw = text(po->get_raw_path().string()) | xflex;
            Element edit = text(po->get_raw_path().parent_path() / po->get_editable_info().get_full_base_name());

            return vbox({title, raw, edit});
        });

    // === FULL BASE NAME ===
    InputOption full_base_name_input_option = InputOption::Default();
    full_base_name_input_option.content = &_edit_full_base_name;
    full_base_name_input_option.multiline = false;
    full_base_name_input_option.on_change = [this]()
    {
        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        const std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
        po->get_editable_info().set_full_base_name(_edit_full_base_name);
    };
    Component full_base_name_input = Input(full_base_name_input_option);
    Component full_base_name =
        Renderer(full_base_name_input,
                 [this, full_base_name_input]()
                 {
                     Element title = text("Full Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         return vbox({title, text("No file selected")});
                     }

                     std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                     _edit_full_base_name = po->get_editable_info().get_full_base_name();

                     Element raw = text(po->get_raw_info().get_full_base_name()) | xflex;
                     Element edit = full_base_name_input->Render() | xflex;

                     return vbox({title, raw, edit});
                 });

    // === BASE NAME ===
    InputOption base_name_input_option = InputOption::Default();
    base_name_input_option.content = &_edit_base_name;
    base_name_input_option.multiline = false;
    base_name_input_option.on_change = [this]()
    {
        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
        po->get_editable_info().set_base_name(_edit_base_name);
    };
    Component base_name_input = Input(base_name_input_option);
    Component base_name =
        Renderer(base_name_input,
                 [this, base_name_input]()
                 {
                     Element title = text("Base Name:") | bgcolor(Color::GrayLight) | color(Color::Black);

                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         return vbox({title, text("No file selected")});
                     }

                     std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                     _edit_base_name = po->get_editable_info().get_base_name();

                     Element raw = text(po->get_raw_info().get_base_name()) | xflex;
                     Element edit = base_name_input->Render() | xflex;

                     return vbox({title, raw, edit});
                 });

    // === NAME SECTION ===
    InputOption name_section_input_option = InputOption::Default();
    name_section_input_option.content = &_edit_name_section;
    name_section_input_option.multiline = false;
    name_section_input_option.on_change = [this]()
    {
        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
        po->get_editable_info().set_name_section(_edit_name_section);
    };
    Component name_section_input = Input(name_section_input_option);
    Component name_section =
        Renderer(name_section_input,
                 [this, name_section_input]()
                 {
                     Element title = text("Name Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         return vbox({title, text("No file selected")});
                     }

                     std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                     _edit_name_section = po->get_editable_info().get_name_section();

                     Element raw = text(po->get_raw_info().get_name_section()) | xflex;
                     Element edit = name_section_input->Render() | xflex;

                     return vbox({title, raw, edit});
                 });

    // === TAG SECTION ===
    InputOption tag_section_input_option = InputOption::Default();
    tag_section_input_option.content = &_edit_tag_section;
    tag_section_input_option.multiline = false;
    tag_section_input_option.on_change = [this]()
    {
        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
        po->get_editable_info().set_tag_section(_edit_tag_section);
    };
    Component tag_section_input = Input(tag_section_input_option);
    Component tag_section =
        Renderer(tag_section_input,
                 [this, tag_section_input]()
                 {
                     Element title = text("Tag Section:") | bgcolor(Color::GrayLight) | color(Color::Black);

                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         return vbox({title, text("No file selected")});
                     }

                     std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                     _edit_tag_section = po->get_editable_info().get_tag_section();

                     Element raw = text(po->get_raw_info().get_tag_section()) | xflex;
                     Element edit = tag_section_input->Render() | xflex;

                     return vbox({title, raw, edit});
                 });

    // === EXTENSION ===
    InputOption extension_input_option = InputOption::Default();
    extension_input_option.content = &_edit_extension;
    extension_input_option.multiline = false;
    extension_input_option.on_change = [this]()
    {
        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
        po->get_editable_info().set_extension(_edit_extension);
    };
    Component extension_input = Input(extension_input_option);
    Component extension =
        Renderer(extension_input,
                 [this, extension_input]()
                 {
                     Element title = text("Extension:") | bgcolor(Color::GrayLight) | color(Color::Black);

                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         return vbox({title, text("No file selected")});
                     }

                     std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                     _edit_extension = po->get_editable_info().get_extension();

                     Element raw = text(po->get_raw_info().get_extension()) | xflex;
                     Element edit = extension_input->Render() | xflex;

                     return vbox({title, raw, edit});
                 });

    return Container::Vertical({dirty, path, full_base_name, base_name, name_section, tag_section, extension});
}

} // namespace path_tag_editor