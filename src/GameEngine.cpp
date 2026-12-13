
#include "campus/GameEngine.h"
#include <algorithm>
#include <limits>

namespace campus {

// ==================================================
// 1. 初始化遊戲引擎
// ==================================================

GameEngine::GameEngine(
    const Config& cfg, IUserInterface& ui,
    Rng& rng, SaveManager& save)

    : cfg_(cfg), ui_(ui), rng_(rng), save_(save),
      factory_(cfg, rng),
      actions_(factory_.createAll()),
      events_(cfg, rng),
      endings_(cfg),
      player_(Player::fromConfig(cfg)),

      weeks_(std::max(
          1, cfg.getInt("rules.weeks", 16))),

      apPerDay_(std::max(
          1, cfg.getInt("rules.apPerDay", 3))),

      burnoutThreshold_(std::clamp(
          cfg.getInt("rules.burnoutThreshold", 100),
          0, 100)),

      burnoutPenalty_(std::max(
          0, cfg.getInt("rules.burnoutPenalty", 5))),

      weeklyDecay_(std::max(
          0, cfg.getInt("rules.weeklyDecay", 5))),

      weeklySocialDecay_(std::max(
          0, cfg.getInt("rules.weeklySocialDecay", 3))) {

    // 註冊介面為玩家數值的 Observer
    player_.addObserver(&ui_);
}

// ==================================================
// 2. 開始新遊戲
// ==================================================

void GameEngine::startNewGame() {

    player_.restoreProgress(
        Player::fromConfig(cfg_)
    );

    result_ = nullptr;

    // 開始新遊戲時移除舊存檔
    save_.remove();
}

// ==================================================
// 3. 讀取存檔
// ==================================================

bool GameEngine::loadGame() {

    if (!save_.load(player_))
        return false;

    result_ = nullptr;

    return true;
}

// ==================================================
// 4. 遊戲主選單
// ==================================================

int GameEngine::run() {

    while (true) {

        const auto choice =
            ui_.showMainMenu(save_.exists());

        if (choice == MainMenuChoice::Quit)
            return 0;

        if (choice == MainMenuChoice::NewGame) {

            startNewGame();

        } else if (choice == MainMenuChoice::Continue) {

            if (!loadGame()) {
                ui_.showMessage(
                    "讀檔失敗，請重新選擇。"
                );
                continue;
            }

        } else {
            continue;
        }

        play();

        return 0;
    }
}

// ==================================================
// 5. 顯示待處理訊息
// ==================================================

void GameEngine::flushNotes() {

    for (const auto& note : player_.takeNotes()) {
        ui_.showMessage(note);
    }
}

// ==================================================
// 6. 檢查提前結局
// ==================================================

const Ending* GameEngine::checkEarlyEnding() {

    if (!result_) {

        result_ = endings_.evaluate(
            player_, EndingType::Early
        );
    }

    return result_;
}

// ==================================================
// 7. 每日遊戲流程
// ==================================================

GameEngine::DayResult GameEngine::playDay() {

    if (checkEarlyEnding())
        return DayResult::Ended;

    // ------------------------------
    // Morning：早上
    // ------------------------------

    player_.resetActionPoints(apPerDay_);
    player_.setLateNightToday(false);

    ui_.showDayStart(player_);

    // 結算已經到期的小考
    events_.resolvePending(player_);
    flushNotes();

    if (checkEarlyEnding())
        return DayResult::Ended;

    // 判斷是否發生隨機事件
    if (const GameEvent* event =
            events_.pickEvent(player_)) {

        ui_.showEvent(*event);

        const auto choices = event->getChoices();

        if (!choices.empty()) {

            while (true) {

                const int choice =
                    ui_.chooseEventOption(*event);

                if (choice == kQuit)
                    return DayResult::Quit;

                if (choice >= 0 &&
                    static_cast<std::size_t>(choice)
                        < choices.size()) {

                    event->applyChoice(choice, player_);
                    break;
                }

                ui_.showMessage("無效的事件選項。");
            }
        }

        flushNotes();

        if (checkEarlyEnding())
            return DayResult::Ended;
    }

    // ------------------------------
    // Afternoon：白天
    // ------------------------------

    std::vector<const Action*> menu;

    for (const auto& action : actions_) {
        menu.push_back(action.get());
    }

    while (player_.getActionPoints() > 0) {

        // 是否還有可以執行的行動
        const bool available = std::any_of(
            menu.begin(), menu.end(),

            [&](const Action* a) {
                return a && a->canDo(player_);
            }
        );

        if (!available)
            break;

        const int choice =
            ui_.chooseAction(player_, menu);

        if (choice == kQuit)
            return DayResult::Quit;

        if (choice == kEndDay)
            break;

        // 檢查行動索引是否合法
        if (choice < 0 ||
            static_cast<std::size_t>(choice)
                >= actions_.size() ||
            !actions_[choice]) {

            ui_.showMessage("無效的行動選項。");
            continue;
        }

        // 執行選擇的行動
        actions_[choice]->perform(player_);

        flushNotes();

        if (checkEarlyEnding())
            return DayResult::Ended;
    }

    // ------------------------------
    // Evening：晚上
    // ------------------------------

    // 更新連續熬夜天數
    const int streak = player_.lateNightStreak();

    player_.setLateNightStreak(
        player_.lateNightToday()
            ? (streak < std::numeric_limits<int>::max()
                ? streak + 1 : streak)
            : 0
    );

    // 壓力過高造成健康下降
    if (player_.getStress() >= burnoutThreshold_) {

        player_.addHealth(-burnoutPenalty_);

        ui_.showMessage(
            "壓力過高，健康下降！"
        );
    }

    ui_.showEvening(player_);

    if (checkEarlyEnding())
        return DayResult::Ended;

    return DayResult::Continue;
}

// ==================================================
// 8. 每週結算
// ==================================================

void GameEngine::endOfWeek(
    const StatSnapshot& weekStart) {

    // 學業與社交自然衰減
    player_.addAcademic(-weeklyDecay_);
    player_.addSocial(-weeklySocialDecay_);

    // 更新連續壓力爆表週數
    const int streak = player_.maxStressWeeks();

    player_.setMaxStressWeeks(
        player_.getStress() >= burnoutThreshold_
            ? (streak < std::numeric_limits<int>::max()
                ? streak + 1 : streak)
            : 0
    );

    // 顯示每週結算
    ui_.showWeekSummary(player_, weekStart);

    checkEarlyEnding();
}

// ==================================================
// 9. 完整學期遊戲迴圈
// ==================================================

const Ending* GameEngine::play() {

    if (result_)
        return result_;

    StatSnapshot weekStart = player_.snapshot();

    checkEarlyEnding();

    // 持續進行，直到學期結束或提前結局
    while (!result_ && player_.week() <= weeks_) {

        // 每週第一天記錄數值
        if (player_.day() == 1) {
            weekStart = player_.snapshot();
        }

        // 進行一天
        const DayResult dayResult = playDay();

        // 玩家中途離開
        if (dayResult == DayResult::Quit) {

            ui_.showMessage(
                "離開遊戲；保留上次週末存檔。"
            );

            return nullptr;
        }

        // 觸發提前結局
        if (dayResult == DayResult::Ended)
            break;

        const bool weekEnd = player_.isWeekEnd();

        // 週末結算
        if (weekEnd) {
            endOfWeek(weekStart);
        }

        // 推進至下一天
        player_.advanceDay();

        // 每週末自動存檔
        if (weekEnd && !result_ &&
            player_.week() <= weeks_) {

            ui_.showMessage(
                save_.save(player_)
                    ? "本週進度已自動存檔。"
                    : "自動存檔失敗。"
            );
        }
    }

    // 如果沒有提前結局，判定期末結局
    if (!result_) {

        result_ = endings_.evaluate(
            player_, EndingType::Final
        );
    }

    // 顯示結局並移除存檔
    if (result_) {

        ui_.showEnding(*result_, player_);

        save_.remove();
    }

    return result_;
}

} // namespace campus
