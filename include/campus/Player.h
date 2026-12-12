#pragma once
// Player:玩家本身,持有 Stats、金錢、道具、行動點與時間。
#include <string>
#include <vector>
#include "campus/Config.h"
#include "campus/Observer.h"
#include "campus/Stats.h"

namespace campus {

// 某一刻的數值快照,週末結算用來算「這週變化」
struct StatSnapshot {
    int academic, health, stress, social, money;
};

class Player {
public:
    explicit Player(int daysPerWeek = 5);
    static Player fromConfig(const Config& cfg);
    void restoreProgress(Player restored);

    // ---- 數值(轉給 Stats,範圍檢查在 Stats 裡)----
    Stats& stats() { return stats_; }
    const Stats& stats() const { return stats_; }
    int getAcademic() const { return stats_.getAcademic(); }
    int getHealth() const { return stats_.getHealth(); }
    int getStress() const { return stats_.getStress(); }
    int getSocial() const { return stats_.getSocial(); }
    void addAcademic(int d) { stats_.addAcademic(d); }
    void addHealth(int d) { stats_.addHealth(d); }
    void addStress(int d) { stats_.addStress(d); }
    void addSocial(int d) { stats_.addSocial(d); }

    // ---- 金錢(不會小於 0)----
    int getMoney() const { return money_; }
    void addMoney(int delta);
    void setMoney(int v) { money_ = v < 0 ? 0 : v; }

    // ---- 行動點 ----
    int getActionPoints() const { return actionPoints_; }
    void resetActionPoints(int n) { actionPoints_ = n < 0 ? 0 : n; }
    void useActionPoints(int n);  // 最多扣到 0

    // ---- 時間(totalDay 從 0 開始算起)----
    int daysPerWeek() const { return daysPerWeek_; }
    int totalDay() const { return totalDay_; }
    void setTotalDay(int d) { totalDay_ = d < 0 ? 0 : d; }
    int week() const { return totalDay_ / daysPerWeek_ + 1; }       // 第幾週(從 1)
    int day() const { return totalDay_ % daysPerWeek_ + 1; }        // 週內第幾天(從 1)
    bool isWeekEnd() const { return day() == daysPerWeek_; }
    void advanceDay() { ++totalDay_; }

    // ---- 熬夜、崩潰追蹤 ----
    bool lateNightToday() const { return lateNightToday_; }
    void setLateNightToday(bool v) { lateNightToday_ = v; }
    int lateNightStreak() const { return lateNightStreak_; }   // 到昨天為止連續熬夜幾天
    void setLateNightStreak(int v) { lateNightStreak_ = v; }
    int maxStressWeeks() const { return maxStressWeeks_; }     // 壓力連續幾週維持 100
    void setMaxStressWeeks(int v) { maxStressWeeks_ = v; }

    // ---- 突擊小考(教授宣布後,一週後檢查)----
    const std::vector<int>& pendingQuizDays() const { return pendingQuizDays_; }
    void addPendingQuiz(int dueDay) { pendingQuizDays_.push_back(dueDay); }
    void setPendingQuizDays(std::vector<int> v) { pendingQuizDays_ = std::move(v); }
    void removePendingQuiz(int dueDay);

    // ---- 道具(有時間再做的商店預留)----
    const std::vector<std::string>& items() const { return items_; }
    void addItem(const std::string& item) { items_.push_back(item); }
    void setItems(std::vector<std::string> v) { items_ = std::move(v); }

    // ---- 訊息:規則執行時留下要給玩家看的文字,由 GameEngine 交給介面顯示 ----
    void addNote(const std::string& msg) { notes_.push_back(msg); }
    std::vector<std::string> takeNotes();

    // ---- 觀察者(金錢變化也一併通知)----
    void addObserver(StatsObserver* observer);
    void clearObservers();

    StatSnapshot snapshot() const;

private:
    Stats stats_;
    int money_ = 500;
    int actionPoints_ = 0;
    int daysPerWeek_;
    int totalDay_ = 0;
    bool lateNightToday_ = false;
    int lateNightStreak_ = 0;
    int maxStressWeeks_ = 0;
    std::vector<int> pendingQuizDays_;
    std::vector<std::string> items_;
    std::vector<std::string> notes_;
    std::vector<StatsObserver*> observers_;
};

}  // namespace campus
