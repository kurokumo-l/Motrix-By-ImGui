module;

#include <nlohmann/json.hpp>

export module motrix.engine:json_util;

import std;

namespace motrix::engine::detail {

export [[nodiscard]] inline std::uint64_t
ParseUInt64Field(const nlohmann::json& obj, const char* key, std::uint64_t fallback = 0) noexcept {
    const auto it = obj.find(key);
    if (it == obj.end()) {
        return fallback;
    }
    if (it->is_number_unsigned()) {
        return it->get_ref<const std::uint64_t&>();
    }
    if (it->is_number_integer()) {
        const auto v = it->get_ref<const std::int64_t&>();
        return v > 0 ? static_cast<std::uint64_t>(v) : 0;
    }
    if (it->is_string()) {
        const auto& s = it->get_ref<const std::string&>();
        std::uint64_t val = fallback;
        const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), val);
        if (ec == std::errc{} && ptr == s.data() + s.size()) {
            return val;
        }
    }
    return fallback;
}

export [[nodiscard]] inline int
ParseIntField(const nlohmann::json& obj, const char* key, int fallback = 0) noexcept {
    const auto it = obj.find(key);
    if (it == obj.end()) {
        return fallback;
    }
    if (it->is_number_unsigned()) {
        const auto v = it->get_ref<const std::uint64_t&>();
        if (v <= static_cast<std::uint64_t>((std::numeric_limits<int>::max)())) {
            return static_cast<int>(v);
        }
        return fallback;
    }
    if (it->is_number_integer()) {
        const auto v = it->get_ref<const std::int64_t&>();
        if (v >= (std::numeric_limits<int>::min)() && v <= (std::numeric_limits<int>::max)()) {
            return static_cast<int>(v);
        }
        return fallback;
    }
    if (it->is_string()) {
        const auto& s = it->get_ref<const std::string&>();
        int val = fallback;
        const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), val);
        if (ec == std::errc{} && ptr == s.data() + s.size()) {
            return val;
        }
    }
    return fallback;
}

export [[nodiscard]] inline std::string ReadStr(const nlohmann::json& obj, const char* key) {
    const auto it = obj.find(key);
    if (it != obj.end() && it->is_string()) {
        return it->get_ref<const std::string&>();
    }
    return {};
}

export [[nodiscard]] inline bool
ReadBoolStrOrBool(const nlohmann::json& obj, const char* key, bool fallback = false) {
    const auto it = obj.find(key);
    if (it == obj.end()) {
        return fallback;
    }
    if (it->is_boolean()) {
        return it->get_ref<const bool&>();
    }
    if (it->is_string()) {
        const auto& s = it->get_ref<const std::string&>();
        return s == "true" || s == "1";
    }
    return fallback;
}

export inline void ReadStringArray(const nlohmann::json& obj,
                                   const char* key,
                                   std::vector<std::string>& dest) {
    const auto it = obj.find(key);
    if (it == obj.end() || !it->is_array()) {
        return;
    }
    for (const auto& item : *it) {
        if (item.is_string()) {
            dest.push_back(item.get_ref<const std::string&>());
        }
    }
}

}  // namespace motrix::engine::detail
