#pragma once
// 三種具體事件。
#include "campus/Config.h"
#include "campus/GameEvent.h"

namespace campus {

// 教授宣布下週突擊小考:一週後檢查學業 >= 及格 → 學業 +5,否則壓力 +10
class PopQuizEvent : public GameEvent {
public:
    explicit PopQuizEvent(const Config& cfg);
    std::string getTitle() const override { return "突擊小考"; }
    std::string getDescription() const override { return "教授宣布:下週要突擊小考!"; }
    int weight(const Player& p) const override;
    std::vector<std::string> getChoices() const override { return {"知道了,心裡有數"}; }
    void applyChoice(int choice, Player& p) const override;

    // 小考當天由 EventManager 呼叫,檢查成績
    void resolveQuiz(Player& p) const;

private:
    int base_, lowBonus_, passAcademic_, reward_, penalty_;
};

// 朋友揪你出去玩:社交 >= 40 才會出現
class FriendInviteEvent : public GameEvent {
public:
    explicit FriendInviteEvent(const Config& cfg);
    std::string getTitle() const override { return "朋友邀約"; }
    std::string getDescription() const override { return "朋友揪你出去玩!"; }
    int weight(const Player& p) const override;
    std::vector<std::string> getChoices() const override;
    void applyChoice(int choice, Player& p) const override;
private:
    int base_, minSocial_, goSocial_, goAcademic_, goAp_, refuseStress_;
};

// 作業 Deadline 提前:第 4 週以後,壓力越高越常見
class DeadlineEvent : public GameEvent {
public:
    explicit DeadlineEvent(const Config& cfg);
    std::string getTitle() const override { return "Deadline 提前"; }
    std::string getDescription() const override { return "作業 Deadline 提前了!"; }
    int weight(const Player& p) const override;
    std::vector<std::string> getChoices() const override;
    void applyChoice(int choice, Player& p) const override;
private:
    int base_, minWeek_, rushAcademic_, rushHealth_, skipAp_, skipStress_;
};

}  // namespace campus
