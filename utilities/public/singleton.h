#pragma once

namespace path_tag_editor
{

template <typename T> class singleton
{
public:
    static T& get_singleton()
    {
        static T instance;
        return instance;
    }

    singleton(T&&) = delete;
    singleton(const T&) = delete;
    void operator=(const T&) = delete;

protected:
    singleton() = default;
    virtual ~singleton() = default;
}

}; // namespace path_tag_editor