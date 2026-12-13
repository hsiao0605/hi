
cmake_minimum_required(VERSION 3.16)

project(CampusSurvival LANGUAGES CXX)

# 設定 C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 將目前的核心功能編譯成共用程式庫
add_library(campus_core
    src/Stats.cpp
    src/Player.cpp
    src/Config.cpp
    src/Rng.cpp
    src/SaveManager.cpp
    src/Action.cpp
    src/StudyStrategy.cpp
    src/Actions.cpp
    src/ActionFactory.cpp
    src/Events.cpp
    src/EventManager.cpp
    src/EndingEvaluator.cpp
    src/ConsoleUI.cpp
    src/GameEngine.cpp
)

target_include_directories(campus_core PUBLIC include)

# 正式遊戲執行檔
add_executable(campus_survival main.cpp)

target_link_libraries(
    campus_survival PRIVATE campus_core
)

# 數值平衡模擬器
add_executable(simulate simulate.cpp)
target_link_libraries(simulate PRIVATE campus_core)

# 啟用 CTest
include(CTest)

if(BUILD_TESTING)

    # 提供 Config 測試建立暫存檔的位置
    file(MAKE_DIRECTORY
        "${CMAKE_CURRENT_BINARY_DIR}/tests")

    # 統一建立測試程式
    function(add_campus_test name)

        add_executable(${name} tests/${name}.cpp)

        target_link_libraries(
            ${name} PRIVATE campus_core
        )

        # 避免 Release 模式停用 assert
        if(MSVC)
            target_compile_options(${name} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${name} PRIVATE -UNDEBUG)
        endif()

        add_test(NAME ${name} COMMAND ${name})

    endfunction()

    # 註冊所有測試
    add_campus_test(test_stats)
    add_campus_test(test_player)
    add_campus_test(test_config)
    add_campus_test(test_rng)
    add_campus_test(test_save_manager)
    add_campus_test(test_action)
    add_campus_test(test_study_strategy)
    add_campus_test(test_actions)
    add_campus_test(test_action_factory)
    add_campus_test(test_events)
    add_campus_test(test_event_manager)
    add_campus_test(test_ending_evaluator)
    add_campus_test(test_console_ui)
    add_campus_test(test_game_engine)

endif()
