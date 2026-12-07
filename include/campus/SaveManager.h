#pragma once
// SaveManager:把玩家資料存成 JSON 檔,或從檔案讀回來。
#include <string>
#include "campus/Player.h"

namespace campus {

class SaveManager {
public:
    explicit SaveManager(std::string path = "save.json") : path_(std::move(path)) {}

    bool save(const Player& p) const;
    // 讀檔成功回傳 true,並把內容寫進 p;失敗(檔案不存在、格式錯誤、版本不符)回傳 false,p 不變
    bool load(Player& p) const;
    bool exists() const;
    void remove() const;
    const std::string& path() const { return path_; }

    static constexpr int kVersion = 1;

private:
    std::string path_;
};

}  // namespace campus
