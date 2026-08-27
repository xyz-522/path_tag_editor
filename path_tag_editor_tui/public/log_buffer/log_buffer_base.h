#pragma once

#include "widget/widget.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>


namespace path_tag_editor
{

class log_buffer_base : public widget<log_buffer_base>
{
public:
    using delegate_on_log_added = std::function<void(const std::shared_ptr<log_buffer_base>&, size_t, const std::string&)>;
    using delegate_on_log_cleared = std::function<void(const std::shared_ptr<log_buffer_base>&)>;

public:
    virtual void add_log(const std::string& log);
    virtual void clear_log();
    const std::vector<std::string>& get_logs() const;

public:
    void on_log_added(const delegate_on_log_added& delegate);
    void on_log_cleared(const delegate_on_log_cleared& delegate);

protected:
    std::vector<std::string> _logs;

    delegate_on_log_added _on_log_added;
    delegate_on_log_cleared _on_log_cleared;
};

} // namespace path_tag_editor