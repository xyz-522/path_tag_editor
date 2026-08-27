#include "edit_panel/tag_list/tag_list.h"

#include "ftxui/component/component.hpp"

namespace path_tag_editor
{

tag_list::tag_list()
    : _tag_list_hovered(false)
{
}

Component tag_list::build_widget()
{
    Component filter = tag_filter::build_widget();

    Component tag_list_vertical = Container::Vertical({});
    Component tag_list =
        Renderer(tag_list_vertical,
                 [this, tag_list_vertical]()
                 {
                     tag_list_vertical->DetachAllChildren();

                     // === HANDLE NOTHING SELECTED ===
                     if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
                     {
                         tag_list_vertical->Add(Renderer([this]() { return text("Nothing selected"); }) | xflex);
                         return tag_list_vertical->Render();
                     }

                     // === CREATE CHECK BOXES ===

                     if (get_filtered_tags().empty())
                     {
                         tag_list_vertical->Add(Renderer([this]() { return text("No tags"); }) | xflex);
                     }
                     else
                     {
                         const std::shared_ptr<path_object> po = get_file_list()->get_selected_path_object().lock();

                         for (const std::string& tag : get_filtered_tags())
                         {
                             CheckboxOption checkbox_option = CheckboxOption::Simple();
                             checkbox_option.label = tag;
                             checkbox_option.checked = po->get_editable_info().get_tags().contains(tag);
                             checkbox_option.on_change = [tag, po]()
                             {
                                 if (po->get_editable_info().get_tags().contains(tag))
                                 {
                                     po->get_editable_info().remove_tag(tag);
                                 }
                                 else
                                 {
                                     po->get_editable_info().add_tag(tag);
                                 }
                             };

                             tag_list_vertical->Add(Checkbox(checkbox_option) | xflex);
                         }
                     }

                     return tag_list_vertical->Render();
                 });

    Component tag_list_hoverable = Hoverable(tag_list,
                                             [this, tag_list](bool hovered)
                                             {
                                                 _tag_list_hovered = hovered;
                                                 if (hovered)
                                                 {
                                                     tag_list->TakeFocus();
                                                 }
                                             });

    Component tag_list_scroll = Renderer(
        tag_list_hoverable,
        [this, tag_list_hoverable, tag_list_vertical]()
        {
            return tag_list_hoverable->Render() | xflex |
                   focusPositionRelative(0, tag_list_vertical->ChildCount() > 0
                                                ? static_cast<float>(tag_list_vertical->ActiveChild()->Index()) /
                                                      static_cast<float>(tag_list_vertical->ChildCount())
                                                : 0.f) |
                   vscroll_indicator | yframe;
        });

    return Container::Vertical({filter | xflex, tag_list_scroll | flex}) | xflex;
}

} // namespace path_tag_editor