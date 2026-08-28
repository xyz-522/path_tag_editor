#include "edit_panel/edit_flow/edit_file.h"

#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"

#include <regex>

namespace path_tag_editor
{

edit_file::edit_file()
    : _path_input_str()
    , _regex_input_string("\"")
    , _replacement_string()
    , _regex_case_sensitive(false)
{
}

Component edit_file::build_widget()
{
    InputOption files_input_option = InputOption::Default();
    files_input_option.placeholder = "Enter path here to add, one per line";

    Component files_input = Input(&_path_input_str, "Enter path here to add, one per line", files_input_option);

    Component add_button = Button(
        "Add",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection())
            {
                return;
            }

            if (_path_input_str.empty())
            {
                return;
            }

            std::stringstream ss(_path_input_str);
            std::string line;
            while (std::getline(ss, line))
            {
                if (!line.empty())
                {
                    if (std::filesystem::exists(line))
                    {
                        get_file_list()->get_path_object_collection()->add_path(line);
                        log_if_buffer_valid("add path: " + line);
                    }
                    else
                    {
                        log_if_buffer_valid("add path failed: " + line + ": \npath does not exist");
                    }
                }
            }

            _path_input_str.clear();
        },
        ButtonOption::Ascii());

    Component remove_selected_button = Button(
        "Remove Selected",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection() ||
                get_file_list()->get_selected_path_object().expired())
            {
                return;
            }

            log_if_buffer_valid("remove path: " +
                                get_file_list()->get_selected_path_object().lock()->get_raw_path().string());
            get_file_list()->get_path_object_collection()->remove(get_file_list()->get_selected_path_object().lock());
        },
        ButtonOption::Ascii());

    Component remove_all_button = Button(
        "Remove All",
        [this]()
        {
            if (!get_file_list() || !get_file_list()->get_path_object_collection())
            {
                return;
            }

            log_if_buffer_valid("remove all paths");
            get_file_list()->get_path_object_collection()->clear_paths();
        },
        ButtonOption::Ascii());

    Component clear_input_button = Button("Clear Input", [this]() { _path_input_str.clear(); }, ButtonOption::Ascii());


    InputOption regex_replace_input_option = InputOption::Default();
    files_input_option.multiline = false;

    Component regex_input = Input(&_regex_input_string, "Enter regex here", regex_replace_input_option);
    Component replacement_input = Input(&_replacement_string, "Enter replacement here", regex_replace_input_option);

    Component regex_case_sensitive_checkbox = Checkbox("Case Sensitive", &_regex_case_sensitive);

    Component regex_clear_button = Button("X", [this]() { _regex_input_string.clear(); }, ButtonOption::Ascii());

    Component replacement_clear_button = Button("X", [this]() { _replacement_string.clear(); }, ButtonOption::Ascii());

    Component switch_last_regex_button = Button(
        "Switch Last",
        [this]()
        {
            std::string tmp = _path_input_str;
            _path_input_str = _regex_cache;
            _regex_cache = tmp;
        },
        ButtonOption::Ascii());

    Component regex_and_replacement_clear_button = Button(
        "XX",
        [this]()
        {
            _regex_input_string.clear();
            _replacement_string.clear();
        },
        ButtonOption::Ascii());

    Component regex_replace_button = Button(
        "Regex Replace",
        [this]()
        {
            std::regex pattern(_regex_input_string, _regex_case_sensitive
                                                        ? std::regex::multiline
                                                        : (std::regex::multiline | std::regex::icase));

            _regex_cache = _path_input_str;
            _path_input_str = std::regex_replace(_path_input_str, pattern, _replacement_string);

            log_if_buffer_valid("regex replace: " + _regex_input_string + " / " + _replacement_string + "\nfrom:\n" + _regex_cache + "\nto:\n" + _path_input_str);
        },
        ButtonOption::Ascii());


    // ==============

    Component file_path_editor = Container::Vertical({files_input, clear_input_button});

    Component regex_editor = Container::Vertical(
        {regex_case_sensitive_checkbox, Container::Horizontal({regex_input, regex_clear_button}) | xflex,
         Container::Horizontal({replacement_input, replacement_clear_button}) | xflex,
         regex_and_replacement_clear_button, regex_replace_button, switch_last_regex_button});

    Component edit_buttons = Container::Vertical({add_button, remove_selected_button, remove_all_button});

    Component edit_file =
        Container::Vertical({file_path_editor, Renderer([]() { return separator(); }) | xflex, regex_editor,
                             Renderer([]() { return separator(); }) | xflex, edit_buttons}) |
        borderLight;

    return edit_file;
}

} // namespace path_tag_editor