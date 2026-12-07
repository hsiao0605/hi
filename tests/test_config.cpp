
#include <iostream>
#include <fstream>
#include <cassert>
#include <cstdio>
#include "campus/Config.h"

using namespace campus;

int main() {

    // 建立測試用 JSON 檔案
    const std::string path = "tests/config_test_temp.json";

    {
        std::ofstream file(path);
        file << R"({
            "rules": {
                "daysPerWeek": 5,
                "difficulty": "normal"
            },
            "actions": {
                "study": {
                    "academic": 8
                }
            },
            "eventChance": 0.4
        })";
    }

    // Test 1: 成功讀取檔案
    bool ok = false;
    Config cfg = Config::fromFile(path, &ok);

    assert(ok);
    assert(cfg.loaded());
    std::cout << "Test 1 passed!\n";

    // Test 2: 讀取整數
    assert(cfg.getInt("rules.daysPerWeek", 0) == 5);
    assert(cfg.getInt("actions.study.academic", 0) == 8);
    std::cout << "Test 2 passed!\n";

    // Test 3: 讀取小數
    assert(cfg.getDouble("eventChance", 0.0) == 0.4);
    std::cout << "Test 3 passed!\n";

    // Test 4: 讀取字串
    assert(cfg.getString("rules.difficulty", "") == "normal");
    std::cout << "Test 4 passed!\n";

    // Test 5: 欄位不存在時使用預設值
    assert(cfg.getInt("rules.unknown", 99) == 99);
    std::cout << "Test 5 passed!\n";

    // Test 6: 型別不符合時使用預設值
    assert(cfg.getInt("rules.difficulty", 42) == 42);
    std::cout << "Test 6 passed!\n";

    // Test 7: 檔案不存在
    bool missingOk = true;
    Config missing = Config::fromFile(
        "tests/nonexistent_config_test.json", &missingOk
    );

    assert(!missingOk);
    assert(!missing.loaded());
    std::cout << "Test 7 passed!\n";

    // Test 8: JSON 格式錯誤
    const std::string badPath = "tests/config_bad_test.json";

    {
        std::ofstream file(badPath);
        file << "{ invalid json }";
    }

    bool badOk = true;
    Config bad = Config::fromFile(badPath, &badOk);

    assert(!badOk);
    assert(!bad.loaded());
    std::cout << "Test 8 passed!\n";

    // 清除測試產生的檔案
    std::remove(path.c_str());
    std::remove(badPath.c_str());

    std::cout << "\nAll Config tests passed!\n";

    return 0;
}
