#pragma once

#include <cstdint>
#include <unordered_map>
#include <string>

namespace triton {

// Simple configuration parser (no yaml-cpp dependency required)
// Supports key=value and nested section.key=value formats
class Config {
public:
    Config() = default;

    // Load from file
    bool load(const std::string& filename);

    // Load from string
    bool parse(const std::string& content);

    // Get values
    int64_t get_int(const std::string& key, int64_t default_val = 0) const;
    double get_double(const std::string& key, double default_val = 0.0) const;
    std::string get_string(const std::string& key, const std::string& default_val = "") const;
    bool get_bool(const std::string& key, bool default_val = false) const;

    // Set values
    void set(const std::string& key, const std::string& value);
    void set_int(const std::string& key, int64_t value);
    void set_double(const std::string& key, double value);

    // Iterate
    bool has(const std::string& key) const;

    // Dump all
    std::string to_string() const;

private:
    std::unordered_map<std::string, std::string> values_;

    static std::string trim(const std::string& s);
};

} // namespace triton
