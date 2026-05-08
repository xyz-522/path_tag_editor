#pragma once

namespace path_tag_editor
{

class platform_sign
{
public:
    static constexpr bool is_windows();
    static constexpr bool is_linux();
    static constexpr bool is_macosx();
    static constexpr bool is_unknown();
};

} // namespace path_tag_editor