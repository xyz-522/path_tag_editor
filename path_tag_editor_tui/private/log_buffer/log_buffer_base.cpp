#include "log_buffer/log_buffer_base.h"


namespace path_tag_editor
{
void log_buffer_base::add_log(const std::string& log)
{
    _logs.push_back(log);
    if (_on_log_added)
    {
        _on_log_added(shared_from_this_auto_cast(this), _logs.size() - 1, log);
    }
}

void log_buffer_base::clear_log()
{
    _logs.clear();
    if (_on_log_cleared)
    {
        _on_log_cleared(shared_from_this_auto_cast(this));
    }
}

const std::vector<std::string>& log_buffer_base::get_logs() const { return _logs; }

void log_buffer_base::on_log_added(const delegate_on_log_added& delegate) { _on_log_added = delegate; }

void log_buffer_base::on_log_cleared(const delegate_on_log_cleared& delegate) { _on_log_cleared = delegate; }

} // namespace path_tag_editor