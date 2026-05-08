#include "config.h"
#include <filesystem>
#include <fstream>

namespace path_tag_editor
{

bool config::read_from_file(const std::filesystem::path& path)
{
    try
    {
        // === CHECK FILE PATH EXIST ===
        if (!(std::filesystem::exists(path) && std::filesystem::is_regular_file(path)))
        {
            return false;
        }

        // === OPEN FILE ===
        std::ifstream file(path);

        // === CHECK FILE OPEN ===
        if (!(file.is_open() && file.good()))
        {
            return false;
        }

        // === READ FILE ===
        std::string key_line, value_line;
        while (std::getline(file, key_line) && std::getline(file, value_line))
        {
            config_kv[key_line] = value_line;
        }

        // === CLOSE FILE ===
        file.close();

        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool config::write_to_file(const std::filesystem::path& path)
{
    try
    {
        // === OPEN FILE ===
        std::ofstream file(path);

        // === CHECK FILE OPEN ===
        if (!(file.is_open() && file.good()))
        {
            return false;
        }

        // === WRITE FILE ===
        for (const auto& [key, value] : config_kv)
        {
            file << key << "\n" << value << "\n";
        }

        // === CLOSE FILE ===
        file.flush();
        file.close();

        return true;
    }
    catch (...)
    {
        return false;
    }
}

void config::set(const std::string& key, const std::string& value) { config_kv[key] = value; }

bool config::find(const std::string& key, std::string& value) const
{
    if (exists(key))
    {
        value = config_kv.at(key);
        return true;
    }
    else
    {
        return false;
    }
}

bool config::exists(const std::string& key) const { return config_kv.find(key) != config_kv.end(); }

void config::remove(const std::string& key) { config_kv.erase(key); }

void config::clear() { config_kv.clear(); }

} // namespace path_tag_editor