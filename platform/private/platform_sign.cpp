#include "platform_sign.h"
#include "platform_sign_macro.h"

namespace path_tag_editor
{

constexpr bool platform_sign::is_windows()
{
#ifdef PTE_PLATFORM_WINDOWS
    return true;
#else
    return false;
#endif
}

constexpr bool platform_sign::is_linux()
{
#ifdef PTE_PLATFORM_LINUX
    return true;
#else
    return false;
#endif
}

constexpr bool platform_sign::is_macosx()
{
#ifdef PTE_PLATFORM_MACOSX
    return true;
#else
    return false;
#endif
}

constexpr bool platform_sign::is_unknown()
{
#ifdef PTE_PLATFORM_UNKNOWN
    return true;
#else
    return false;
#endif
}

} // namespace path_tag_editor