#include "file_list/file_filter.h"
#include "ftxui/component/component.hpp"

namespace path_tag_editor
{
file_filter::file_filter()
    : _path_object_collection(nullptr)
    , _filter_string("")
    , _sort_type_index(1)
    , _sort_order_index(0)
{
}

Component file_filter::build_widget()
{
    InputOption filter_input_option = InputOption::Default();
    filter_input_option.multiline = false;
    // filter_input_option.on_change = [this] { _update_filtered_path_objects(); };

    Component filter_input = Input(&_filter_string, "Enter to set filter", filter_input_option);

    Component filter_input_clear_button = Button("X", [this]() { _filter_string = ""; }, ButtonOption::Ascii());

    Component filter_sort_type_toggle = Toggle(ConstStringListRef({"None", "A-Z", "Ext", "Dirty"}), &_sort_type_index);
    Component filter_sort_order_toggle = Toggle(ConstStringListRef({
                                                    "Asc",
                                                    "Desc",
                                                }),
                                                &_sort_order_index);

    Component file_filter =
        Container::Vertical({Container::Horizontal({filter_input | xflex, filter_input_clear_button}),
                             filter_sort_type_toggle, filter_sort_order_toggle}) |
        borderLight;

    Component file_filter_update = Renderer(file_filter,
                                            [this, file_filter]()
                                            {
                                                update_filtered_path_objects();
                                                return file_filter->Render();
                                            });
    return file_filter_update;
}

void file_filter::set_path_object_collection(const std::shared_ptr<path_object_collection>& path_object_collection)
{
    _path_object_collection = path_object_collection;
}

const std::shared_ptr<path_object_collection>& file_filter::get_path_object_collection() const
{
    return _path_object_collection;
}


const std::vector<std::weak_ptr<path_object>>& file_filter::get_filtered_path_objects() const
{
    return _filtered_path_objects;
}


void file_filter::set_filter_string(const std::string& filter_string)
{
    _filter_string = filter_string;
}

const std::string& file_filter::get_filter_string() const
{
    return _filter_string;
}


void file_filter::set_sort_type_index(int sort_type_index)
{
    _sort_type_index = sort_type_index;
}

int file_filter::get_sort_type_index() const
{
    return _sort_type_index;
}


void file_filter::set_sort_order_index(int sort_order_index)
{
    _sort_order_index = sort_order_index;
}

int file_filter::get_sort_order_index() const
{
    return _sort_order_index;
}


void file_filter::update_filtered_path_objects()
{
    if (!get_path_object_collection())
    {
        return;
    }


    _filtered_path_objects.reserve(get_path_object_collection()->get_path_objects().size());

    const auto filter_func = [this]()
    {
        if (get_filter_string().empty())
        {
            return path_object_collection::filter_func_type([](const std::shared_ptr<path_object>& po)
                                                            { return true; });
        }

        return path_object_collection::filter_func_type(
            [this](const std::shared_ptr<path_object>& po)
            {
                std::string lower_full_base_name = po->get_raw_info().get_full_base_name();
                std::string lower_filter_string = get_filter_string();

                std::transform(lower_full_base_name.begin(), lower_full_base_name.end(), lower_full_base_name.begin(),
                               [](unsigned char c) { return std::tolower(c); });
                std::transform(lower_filter_string.begin(), lower_filter_string.end(), lower_filter_string.begin(),
                               [](unsigned char c) { return std::tolower(c); });

                return lower_full_base_name.find(lower_filter_string) != std::string::npos;
            });
    }();

    const auto sort_func = [this]()
    {
        switch (get_sort_order_index())
        {
        default:
        case 0:
            switch (get_sort_type_index())
            {
            default:
            case 0: // none
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b) { return true; });
            case 1: // a - z
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return a.lock()->get_raw_info().get_full_base_name() <
                               b.lock()->get_raw_info().get_full_base_name();
                    });
            case 2: // ext
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return a.lock()->get_raw_info().get_extension() < b.lock()->get_raw_info().get_extension();
                    });
            case 3: // dirty
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return a.lock()->is_editable_info_dirty() && !b.lock()->is_editable_info_dirty();
                    });
            }
        case 1:
            switch (get_sort_type_index())
            {
            default:
            case 0: // none
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b) { return true; });
            case 1: // a - z
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return a.lock()->get_raw_info().get_full_base_name() >
                               b.lock()->get_raw_info().get_full_base_name();
                    });
            case 2: // ext
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return a.lock()->get_raw_info().get_extension() > b.lock()->get_raw_info().get_extension();
                    });
            case 3: // dirty
                return path_object_collection::sort_func_type(
                    [](const std::weak_ptr<path_object>& a, const std::weak_ptr<path_object>& b)
                    {
                        if (a.expired() || b.expired())
                        {
                            if (a.expired() && !b.expired())
                            {
                                return false;
                            }
                            return true;
                        }

                        return !a.lock()->is_editable_info_dirty() && b.lock()->is_editable_info_dirty();
                    });
            }
        }
    }();

    _filtered_path_objects = _path_object_collection->filter_path_objects(filter_func, sort_func);


    if (_on_filter_update)
    {
        _on_filter_update(shared_from_this_auto_cast(this));
    }
}

void file_filter::on_filter_update(const delegate_on_filter_update& delegate)
{
    _on_filter_update = delegate;
}


} // namespace path_tag_editor