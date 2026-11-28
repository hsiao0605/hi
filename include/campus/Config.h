#pragma once
// ConfigLoader / GameConfig:讀取 balance.json。
// 取值時一律給預設值,所以檔案缺少某個欄位(或整個檔案不存在)遊戲也能跑。
#include <string>
#include <nlohmann/json.hpp>

namespace campus {

class Config {
public:
    Config() = default;
    explicit Config(nlohmann::json root) : root_(std::move(root)), loaded_(true) {}

    // 讀檔;失敗時回傳空設定(全部用預設值),ok 會是 false
    static Config fromFile(const std::string& path, bool* ok = nullptr);

    // path 用 '.' 分隔,例如 "actions.study.academic"
    int getInt(const std::string& path, int defaultValue) const;
    double getDouble(const std::string& path, double defaultValue) const;
    std::string getString(const std::string& path, const std::string& defaultValue) const;

    bool loaded() const { return loaded_; }

private:
    const nlohmann::json* find(const std::string& path) const;

    nlohmann::json root_ = nlohmann::json::object();
    bool loaded_ = false;
};

}  // namespace campus
