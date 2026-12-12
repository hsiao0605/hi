
#include "campus/Config.h"
#include <charconv>     
#include <cstddef>     
#include <cstdint>
#include <limits>  
#include <fstream>
#include <utility>
#include <string_view> 
#include <system_error> 
#include <type_traits> 
namespace {
namespace campus {
// [1] 新增：支援陣列索引
const nlohmann::json* child(const nlohmann::json& node, std::string_view key) {
    if (node.is_object()) {
        const auto it = node.find(key);
        return it != node.end() ? &*it : nullptr;
    }

    if (node.is_array()) {
        std::size_t index = 0;
        const char* end = key.data() + key.size();
        const auto [ptr, ec] = std::from_chars(key.data(), end, index);

        if (ec == std::errc{} && ptr == end && index < node.size())
            return &node[index];
    }

    return nullptr;
}
/// [修改2] 修正 convert 的條件判斷與大括號結構
template <typename T>
std::optional<T> convert(const nlohmann::json* value) {
    if (value == nullptr)
        return std::nullopt;

    if constexpr (std::is_same_v<T, int>) {
        using Limits = std::numeric_limits<int>;

        if (value->is_number_unsigned()) {
            const auto n = value->get<std::uint64_t>();

            if (n <= static_cast<std::uint64_t>(Limits::max()))
                return static_cast<int>(n);

        } else if (value->is_number_integer()) {
            const auto n = value->get<std::int64_t>();

            if (n >= Limits::min() && n <= Limits::max())
                return static_cast<int>(n);
        }

    } else if constexpr (std::is_same_v<T, double>) {
        if (value->is_number())
            return value->get<double>();

    } else if constexpr (std::is_same_v<T, bool>) {
        if (value->is_boolean())
            return value->get<bool>();

    } else if constexpr (std::is_same_v<T, std::string>) {
        if (value->is_string())
            return value->get<std::string>();
    }

    return std::nullopt;
}

} // namespace
// 1. 從 JSON 檔案讀取設定
Config Config::fromFile(const std::string& path,
                        bool* ok) {
    if (ok != nullptr)
        *ok = false;

    std::ifstream file(path);

    if (!file.is_open())
        return Config();

    try {
        nlohmann::json data;
        file >> data;

        if (!data.is_object())
            return Config();

        if (ok != nullptr)
            *ok = true;

        return Config(std::move(data));
    }
    catch (const nlohmann::json::exception&) {
        return Config();
    }
}

// 2. 根據路徑尋找 JSON 裡面的資料
const nlohmann::json* Config::find(
    const std::string& path) const {

    if (path.empty())
        return nullptr;

    const nlohmann::json* current = &root_;
    size_t start = 0;

    while (start < path.size()) {
        size_t dot = path.find('.', start);

        std::string key = path.substr(
            start,
            dot == std::string::npos
                ? std::string::npos
                : dot - start
        );

        if (!current->is_object())
            return nullptr;

        auto it = current->find(key);

        if (it == current->end())
            return nullptr;

        current = &(*it);

        if (dot == std::string::npos)
            return current;

        start = dot + 1;
    }

    return nullptr;
}

// 3. 讀取整數
int Config::getInt(const std::string& path,
                   int defaultValue) const {

    const auto* value = find(path);

    if (value != nullptr &&
        value->is_number_integer()) {
        return value->get<int>();
    }

    return defaultValue;
}

// 4. 讀取小數
double Config::getDouble(
    const std::string& path,
    double defaultValue) const {

    const auto* value = find(path);

    if (value != nullptr &&
        value->is_number()) {
        return value->get<double>();
    }

    return defaultValue;
}

// 5. 讀取文字
std::string Config::getString(
    const std::string& path,
    const std::string& defaultValue) const {

    const auto* value = find(path);

    if (value != nullptr &&
        value->is_string()) {
        return value->get<std::string>();
    }

    return defaultValue;
}
// [3] 新增：整數範圍檢查
        using Limits = std::numeric_limits<int>;

        if (value->is_number_unsigned()) {
            const auto n = value->get<std::uint64_t>();
            if (n <= static_cast<std::uint64_t>(Limits::max()))
                return static_cast<int>(n);
        } else if (value->is_number_integer()) {
            const auto n = value->get<std::int64_t>();
            if (n >= Limits::min() && n <= Limits::max())
                return static_cast<int>(n);
        }
    } else if constexpr (std::is_same_v<T, double>) {
        if (value->is_number())
            return value->get<double>();
    } else if constexpr (std::is_same_v<T, bool>) {
        if (value->is_boolean())
            return value->get<bool>();
    } else if constexpr (std::is_same_v<T, std::string>) {
        if (value->is_string())
            return value->get<std::string>();
    }
        return std::nullopt;
}

} // namespace

} // namespace campus

