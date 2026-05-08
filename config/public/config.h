#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

namespace path_tag_editor
{

class config
{
public:
    bool read_from_file(const std::filesystem::path& path);
    bool write_to_file(const std::filesystem::path& path);

public:
    void set(const std::string& key, const std::string& value);
    bool find(const std::string& key, std::string& value) const;
    bool exists(const std::string& key) const;
    void remove(const std::string& key);
    void clear();

protected:
    std::unordered_map<std::string, std::string> config_kv;
};

} // namespace path_tag_editor