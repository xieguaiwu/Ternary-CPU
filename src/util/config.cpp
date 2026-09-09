#include "config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>

namespace triton {

std::string Config::trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool Config::load(const std::string& filename) {
    std::ifstream f(filename);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    return parse(ss.str());
}

bool Config::parse(const std::string& content) {
    std::string current_section;
    std::istringstream stream(content);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;

        // Section header [section]
        if (line[0] == '[') {
            auto end = line.find(']');
            if (end != std::string::npos)
                current_section = trim(line.substr(1, end - 1));
            continue;
        }

        // Key = value
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = trim(line.substr(0, eq));
        std::string value = trim(line.substr(eq + 1));

        if (!current_section.empty())
            key = current_section + "." + key;

        values_[key] = value;
    }
    return true;
}

int64_t Config::get_int(const std::string& key, int64_t default_val) const {
    auto it = values_.find(key);
    if (it == values_.end()) return default_val;
    return std::stoll(it->second);
}

double Config::get_double(const std::string& key, double default_val) const {
    auto it = values_.find(key);
    if (it == values_.end()) return default_val;
    return std::stod(it->second);
}

std::string Config::get_string(const std::string& key, const std::string& default_val) const {
    auto it = values_.find(key);
    if (it == values_.end()) return default_val;
    return it->second;
}

bool Config::get_bool(const std::string& key, bool default_val) const {
    auto it = values_.find(key);
    if (it == values_.end()) return default_val;
    std::string v = it->second;
    std::transform(v.begin(), v.end(), v.begin(), ::tolower);
    return v == "true" || v == "yes" || v == "1" || v == "on";
}

void Config::set(const std::string& key, const std::string& value) {
    values_[key] = value;
}

void Config::set_int(const std::string& key, int64_t value) {
    values_[key] = std::to_string(value);
}

void Config::set_double(const std::string& key, double value) {
    values_[key] = std::to_string(value);
}

bool Config::has(const std::string& key) const {
    return values_.find(key) != values_.end();
}

std::string Config::to_string() const {
    std::string result;
    std::string current_section;
    for (const auto& [key, value] : values_) {
        auto dot = key.find('.');
        if (dot != std::string::npos) {
            std::string section = key.substr(0, dot);
            std::string subkey = key.substr(dot + 1);
            if (section != current_section) {
                result += "[" + section + "]\n";
                current_section = section;
            }
            result += subkey + " = " + value + "\n";
        } else {
            result += key + " = " + value + "\n";
        }
    }
    return result;
}

} // namespace triton
