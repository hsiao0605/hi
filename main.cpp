
#include "campus/Config.h"
#include "campus/ConsoleUI.h"
#include "campus/GameEngine.h"
#include "campus/Rng.h"
#include "campus/SaveManager.h"

#include <charconv>
#include <iostream>
#include <optional>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main(int argc, char* argv[]) {

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    using namespace campus;

    std::string configPath = "balance.json";
    std::string savePath = "save.json";
    std::optional<unsigned> seed;

    // 1. 處理命令列參數
    for (int i = 1; i < argc; ++i) {

        std::string arg = argv[i];

        if (arg == "--help") {
            std::cout
                << "Campus Survival\n"
                << "--seed N       固定亂數種子\n"
                << "--config PATH  指定設定檔\n"
                << "--save PATH    指定存檔路徑\n"
                << "--help         顯示使用方式\n";

            return 0;
        }

        else if (arg == "--config" && i + 1 < argc) {
            configPath = argv[++i];
        }

        else if (arg == "--save" && i + 1 < argc) {
            savePath = argv[++i];
        }

        else if (arg == "--seed" && i + 1 < argc) {

            std::string value = argv[++i];
            unsigned number = 0;

            const char* end = value.data() + value.size();

            auto result = std::from_chars(
                value.data(), end, number
            );

            if (result.ec != std::errc{} ||
                result.ptr != end) {

                std::cerr << "無效的亂數種子。\n";
                return 1;
            }

            seed = number;
        }

        else {
            std::cerr << "無效的參數：" << arg << '\n'
                      << "請使用 --help 查看說明。\n";

            return 1;
        }
    }

    // 2. 載入遊戲設定
    bool loaded = false;

    Config cfg = Config::fromFile(
        configPath, &loaded
    );

    if (!loaded) {
        std::cout
            << "無法讀取設定檔："
            << configPath << '\n'
            << "將使用預設遊戲數值。\n";
    }

    // 3. 建立亂數系統
    Rng rng;

    if (seed.has_value()) {
        rng.reseed(*seed);
    }

    std::cout << "亂數種子：" << rng.seed() << '\n';

    // 4. 建立操作介面及存檔系統
    ConsoleUI ui;
    SaveManager save(savePath);

    // 5. 建立遊戲引擎
    GameEngine game(cfg, ui, rng, save);

    // 6. 啟動遊戲
    return game.run();
}
