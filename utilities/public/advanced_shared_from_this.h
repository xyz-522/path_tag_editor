#pragma once

#include <concepts>
#include <memory>

namespace path_tag_editor
{
template <typename T>
    requires requires(T* ptr) { ptr->shared_from_this(); }
std::shared_ptr<T> shared_from_this_auto_cast(T* ptr)
{
    return std::static_pointer_cast<T>(ptr->shared_from_this());
}
} // namespace path_tag_editor