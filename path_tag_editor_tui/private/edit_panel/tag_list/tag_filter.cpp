#include "edit_panel/tag_list/tag_filter.h"

#include "ftxui/component/component.hpp"
#include "path_object.h"
#include "path_object_collection.h"
#include <memory>

namespace path_tag_editor
{

tag_filter::tag_filter()
    : _tags_filter_str()
    , _sort_type_index(2)
    , _sort_order_index(0)
{
}

Component tag_filter::build_widget()
{
    InputOption filter_input_option = InputOption::Default();
    filter_input_option.multiline = false;
    filter_input_option.on_enter = [this]()
    {
        if (_tags_filter_str.empty())
        {
            return;
        }

        if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
        {
            return;
        }

        get_file_list()->get_selected_path_object().lock()->get_editable_info().add_tag(_tags_filter_str);
        _tags_filter_str = "";
    };

    Component filter_input = Input(&_tags_filter_str, "Enter to set filter", filter_input_option);

    Component filter_clear_button = Button("X", [this]() { _tags_filter_str = ""; }, ButtonOption::Ascii());

    Component add_button = Button(
        "+",
        [this]()
        {
            if (_tags_filter_str.empty())
            {
                return;
            }

            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            get_file_list()->get_selected_path_object().lock()->get_editable_info().add_tag(_tags_filter_str);
        },
        ButtonOption::Ascii());

    Component remove_button = Button(
        "-",
        [this]()
        {
            if (_tags_filter_str.empty())
            {
                return;
            }

            if (!get_file_list() || get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            get_file_list()->get_selected_path_object().lock()->get_editable_info().remove_tag(_tags_filter_str);
        },
        ButtonOption::Ascii());

    Component sort_toggle_a = Toggle(ConstStringListRef({"None", "A-Z", "Relevance"}), &_sort_type_index);
    Component sort_toggle_b = Toggle(ConstStringListRef({"Asc", "Desc"}), &_sort_order_index);

    Component filter_layout =
        Container::Vertical(
            {Container::Horizontal({filter_input | xflex, filter_clear_button, add_button, remove_button}),
             sort_toggle_a, sort_toggle_b}) |
        borderLight | xflex;

    Component filter_update = Renderer(filter_layout,
                                       [this, filter_layout]()
                                       {
                                           update_filtered_tags();
                                           return filter_layout->Render();
                                       });
    return filter_update;
}


void tag_filter::update_filtered_tags()
{
    _filtered_tags.clear();

    if (!get_file_list() || !get_file_list()->get_path_object_collection() ||
        get_file_list()->get_selected_path_object().expired())
    {
        return;
    }

    const std::shared_ptr<path_object_collection>& path_object_collection =
        get_file_list()->get_path_object_collection();
    const std::weak_ptr<path_object>& selected_path_object = get_file_list()->get_selected_path_object();

    // === FILTER ALL TAGS ===
    std::unordered_set<std::string> filtered_tags_unordered;
    filtered_tags_unordered.reserve(path_object_collection->get_path_objects().size() * 5);

    for (const std::shared_ptr<path_object>& po : path_object_collection->get_path_objects())
    {
        filtered_tags_unordered.insert(po->get_raw_info().get_tags().begin(), po->get_raw_info().get_tags().end());
        filtered_tags_unordered.insert(po->get_editable_info().get_tags().begin(),
                                       po->get_editable_info().get_tags().end());
    }

    if (!_tags_filter_str.empty())
    {
        std::erase_if(filtered_tags_unordered,
                      [this](const std::string& tag)
                      {
                          std::string lower_tag = tag;
                          std::string lower_filter = _tags_filter_str;
                          std::transform(lower_tag.begin(), lower_tag.end(), lower_tag.begin(),
                                         [](unsigned char c) { return std::tolower(c); });
                          std::transform(lower_filter.begin(), lower_filter.end(), lower_filter.begin(),
                                         [](unsigned char c) { return std::tolower(c); });

                          return lower_tag.find(lower_filter) == tag.npos;
                      });
    }

    // === SORT TAGS ===
    _filtered_tags.reserve(filtered_tags_unordered.size());
    _filtered_tags.insert(_filtered_tags.end(), filtered_tags_unordered.begin(), filtered_tags_unordered.end());

    if (_sort_type_index == 1) // A-Z
    {
        if (_sort_order_index == 0)
        {
            std::sort(_filtered_tags.begin(), _filtered_tags.end());
        }
        else
        {
            std::sort(_filtered_tags.begin(), _filtered_tags.end(), std::greater<std::string>());
        }
    }
    else if (_sort_type_index == 2) // Relevance
    {
        const std::unordered_set<std::string>& current_selected_file_tags =
            selected_path_object.lock()->get_editable_info().get_tags();

        // calc relevance
        const std::unordered_map<std::string, size_t>& tag_relevance =
            path_object_collection->get_relevance_for_tags(current_selected_file_tags);

        if (_sort_order_index == 0)
        {
            std::sort(_filtered_tags.begin(), _filtered_tags.end(),
                      [&tag_relevance](const std::string& a, const std::string& b)
                      {
                          if (tag_relevance.contains(a) && tag_relevance.contains(b))
                          {
                              return tag_relevance.at(a) > tag_relevance.at(b);
                          }
                          else if (tag_relevance.contains(a))
                          {
                              return true;
                          }
                          else if (tag_relevance.contains(b))
                          {
                              return false;
                          }
                          else
                          {
                              return a < b;
                          }
                      });
        }
        else
        {
            std::sort(_filtered_tags.begin(), _filtered_tags.end(),
                      [&tag_relevance](const std::string& a, const std::string& b)
                      {
                          if (tag_relevance.contains(a) && tag_relevance.contains(b))
                          {
                              return tag_relevance.at(a) < tag_relevance.at(b);
                          }
                          else if (tag_relevance.contains(a))
                          {
                              return false;
                          }
                          else if (tag_relevance.contains(b))
                          {
                              return true;
                          }
                          else
                          {
                              return a > b;
                          }
                      });
        }
    }
}

const std::vector<std::string>& tag_filter::get_filtered_tags() const
{
    return _filtered_tags;
}

} // namespace path_tag_editor