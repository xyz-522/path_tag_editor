#include "edit_panel/edit_flow/edit_buttons.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/component_base.hpp"
#include "path_object.h"
#include <memory>


namespace path_tag_editor
{

Component edit_buttons::build_widget()
{
    Component apply = Button(
        "Apply",
        [this]()
        {
            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            const std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

            if (po->is_editable_info_dirty())
            {
                const std::filesystem::path raw_path = po->get_raw_path();
                const std::filesystem::path new_path = po->get_edited_path();
                std::string error_msg;

                if (po->apply_editable_info(&error_msg))
                {
                    log_if_buffer_valid("rename success: " + raw_path.string() + " -> " + new_path.string());
                }
                else
                {
                    log_if_buffer_valid("rename failed: " + raw_path.string() + " -> " + new_path.string() +
                                        ": \nerr msg: " + error_msg);
                }
            }
        },
        ButtonOption::Ascii());

    Component apply_all = Button(
        "Apply All",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection())
            {
                return;
            }

            for (const std::shared_ptr<path_object> po :
                 get_file_list()->get_path_object_collection()->get_path_objects())
            {
                if (po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = po->get_raw_path();
                    const std::filesystem::path new_path = po->get_edited_path();
                    std::string error_msg;

                    if (po->apply_editable_info(&error_msg))
                    {
                        log_if_buffer_valid("rename success: " + raw_path.string() + " -> " + new_path.string());
                    }
                    else
                    {
                        log_if_buffer_valid("rename failed: " + raw_path.string() + " -> " + new_path.string() + ": " +
                                            error_msg);
                    }
                }
            }
        },
        ButtonOption::Ascii());

    Component apply_all_filtered = Button(
        "Apply All Filtered",
        [this]()
        {
            if (!get_file_list())
            {
                return;
            }

            for (const std::weak_ptr<path_object> po : get_file_list()->get_filtered_path_objects())
            {
                if (po.expired())
                {
                    continue;
                }

                std::shared_ptr<path_object> locked_po = po.lock();

                if (locked_po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = locked_po->get_raw_path();
                    const std::filesystem::path new_path = locked_po->get_edited_path();
                    std::string error_msg;

                    if (locked_po->apply_editable_info(&error_msg))
                    {
                        log_if_buffer_valid("rename success: " + raw_path.string() + " -> " + new_path.string());
                    }
                    else
                    {
                        log_if_buffer_valid("rename failed: " + raw_path.string() + " -> " + new_path.string() + ": " +
                                            error_msg);
                    }
                }
            }
        },
        ButtonOption::Ascii());


    Component discard = Button(
        "Discard",
        [this]()
        {
            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
            if (po->is_editable_info_dirty())
            {
                const std::filesystem::path raw_path = po->get_raw_path();
                const std::filesystem::path new_path = po->get_edited_path();

                po->get_editable_info() = po->get_raw_info();

                log_if_buffer_valid("discard edit: " + raw_path.string() + " -x-> " + new_path.string());
            }
        },
        ButtonOption::Ascii());

    Component discard_all = Button(
        "Discard All",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection())
            {
                return;
            }

            for (const std::shared_ptr<path_object> po :
                 get_file_list()->get_path_object_collection()->get_path_objects())
            {
                if (po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = po->get_raw_path();
                    const std::filesystem::path new_path = po->get_edited_path();

                    po->get_editable_info() = po->get_raw_info();

                    log_if_buffer_valid("discard edit: " + raw_path.string() + " -x-> " + new_path.string());
                }
            }
        },
        ButtonOption::Ascii());

    Component discard_all_filtered = Button(
        "Discard All Filtered",
        [this]()
        {
            if (!get_file_list())
            {
                return;
            }

            for (const std::weak_ptr<path_object> po : get_file_list()->get_filtered_path_objects())
            {

                if (po.expired())
                {
                    continue;
                }

                std::shared_ptr<path_object> locked_po = po.lock();

                if (locked_po->is_editable_info_dirty())
                {
                    const std::filesystem::path raw_path = locked_po->get_raw_path();
                    const std::filesystem::path new_path = locked_po->get_edited_path();

                    locked_po->get_editable_info() = locked_po->get_raw_info();

                    log_if_buffer_valid("discard edit: " + raw_path.string() + " -x-> " + new_path.string());
                }
            }
        },
        ButtonOption::Ascii());

    Component clear = Button(
        "Clear",
        [this]()
        {
            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();
            if (!po->get_editable_info().get_tags().empty())
            {
                const std::string removed_tag_section = po->get_editable_info().get_tag_section();
                const std::string name_section = po->get_editable_info().get_name_section();

                po->get_editable_info().clear_tags();

                log_if_buffer_valid("clear tags: " + name_section + " - " + removed_tag_section);
            }
        },
        ButtonOption::Ascii());

    Component clear_all = Button(
        "Clear All",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection())
            {
                return;
            }

            for (const std::shared_ptr<path_object> po :
                 get_file_list()->get_path_object_collection()->get_path_objects())
            {
                if (!po->get_editable_info().get_tags().empty())
                {
                    const std::string removed_tag_section = po->get_editable_info().get_tag_section();
                    const std::string name_section = po->get_editable_info().get_name_section();

                    po->get_editable_info().clear_tags();

                    log_if_buffer_valid("clear tags: " + name_section + " - " + removed_tag_section);
                }
            }
        },
        ButtonOption::Ascii());

    Component clear_all_filtered = Button(
        "Discard All Filtered",
        [this]()
        {
            if (!get_file_list())
            {
                return;
            }

            for (const std::weak_ptr<path_object> po : get_file_list()->get_filtered_path_objects())
            {

                if (po.expired())
                {
                    continue;
                }

                std::shared_ptr<path_object> locked_po = po.lock();

                if (!locked_po->get_editable_info().get_tags().empty())
                {
                    const std::string removed_tag_section = locked_po->get_editable_info().get_tag_section();
                    const std::string name_section = locked_po->get_editable_info().get_name_section();

                    locked_po->get_editable_info().clear_tags();

                    log_if_buffer_valid("clear tags: " + name_section + " - " + removed_tag_section);
                }
            }
        },
        ButtonOption::Ascii());

    Component next = Button(
        "Next",
        [this]()
        {
            if (get_file_list())
            {
                get_file_list()->select_next();
            }
        },
        ButtonOption::Ascii());

    Component previous = Button(
        "Previous",
        [this]()
        {
            if (get_file_list())
            {
                get_file_list()->select_previous();
            }
        },
        ButtonOption::Ascii());

    return Container::Horizontal({Container::Vertical({apply, apply_all, apply_all_filtered}),
                                  Container::Vertical({discard, discard_all, discard_all_filtered}),
                                  Container::Vertical({clear, clear_all, clear_all_filtered}),
                                  Container::Vertical({next, previous})}) |
           borderLight | xflex;
}

} // namespace path_tag_editor