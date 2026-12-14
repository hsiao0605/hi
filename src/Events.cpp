
#include "campus/Events.h"
#include <algorithm>
#include <limits>
#include <string>
namespace campus {

namespace {
// 本檔案內部使用的調整數值
constexpr int kQuizExcellentMargin = 20;  // 超過及格線多少算高分
constexpr int kQuizRelief = 5;
constexpr int kStressPerInvite = 20;
constexpr int kGoRelief = 5;
constexpr int kHighStress = 70;
constexpr int kOverworkHealth = -5;
// 避免權重或日期超出 int 範圍
int boundedInt(long long value) {
    return static_cast<int>(std::clamp(
        value,
        0LL,
        static_cast<long long>(
            std::numeric_limits<int>::max())
    ));
}

}

// ==================================================
// 1. 突擊小考
// ==================================================

PopQuizEvent::PopQuizEvent(const Config& cfg)
    : base_(cfg.getInt("events.quiz.baseWeight", 10)),
      lowBonus_(cfg.getInt("events.quiz.lowBonus", 10)),
      passAcademic_(cfg.getInt("events.quiz.passAcademic", 60)),
      reward_(cfg.getInt("events.quiz.reward", 5)),
      penalty_(cfg.getInt("events.quiz.penalty", 10)) {}

// 學業不足時，小考事件較容易出現
int PopQuizEvent::weight(const Player& p) const {
    return boundedInt(
        static_cast<long long>(base_) +
        (p.getAcademic() < passAcademic_ ? lowBonus_ : 0)
    );
}

// 記錄一週後的小考日期
void PopQuizEvent::applyChoice(
    int choice, Player& p) const {

    if (choice != 0)
        return;

    const int due = boundedInt(
        static_cast<long long>(p.totalDay()) +
        p.daysPerWeek()
    );

    p.addPendingQuiz(due);

    p.addNote("記下小考日期，下週要記得準備！");
    //01
    if (p.getAcademic() < passAcademic_) {
       p.addNote(
            "距離及格還差 " +
            std::to_string(passAcademic_ - p.getAcademic()) +
            " 點學業。"
        );
    }
}

// 小考當天結算
void PopQuizEvent::resolveQuiz(Player& p) const {
    if (p.getAcademic() >= passAcademic_) {
        // 02：高分通過可以減壓
        // (先判斷再加分，避免獎勵影響高分認定)
        const bool excellent =
            p.getAcademic() >= passAcademic_ + kQuizExcellentMargin;
      p.addAcademic(reward_);
      p.addNote("突擊小考及格了！");
      if (excellent) {
            p.addStress(-kQuizRelief);
            p.addNote("考得很好，心情輕鬆多了！");
        }
    } else {
        p.addStress(penalty_);
        p.addNote("突擊小考沒及格，壓力增加了！");
    }
        
}

// ==================================================
// 2. 朋友邀約
// ==================================================

FriendInviteEvent::FriendInviteEvent(const Config& cfg)
    : base_(cfg.getInt("events.friend.baseWeight", 10)),
      minSocial_(cfg.getInt("events.friend.minSocial", 40)),
      goSocial_(cfg.getInt("events.friend.goSocial", 10)),
      goAcademic_(cfg.getInt("events.friend.goAcademic", -5)),
      goAp_(std::max(0,
          cfg.getInt("events.friend.goAp", 1))),
      refuseStress_(cfg.getInt("events.friend.refuseStress", 5)) {}

int FriendInviteEvent::weight(const Player& p) const {

    if (p.getSocial() < minSocial_)
        return 0;

    return std::max(0, base_);
}

std::vector<std::string>
FriendInviteEvent::getChoices() const {

    return {
        "接受邀約，和朋友出去玩",
        "拒絕邀約，留在學校"
    };
}

void FriendInviteEvent::applyChoice(
    int choice, Player& p) const {

    if (choice == 0) {

        p.useActionPoints(goAp_);
        p.addSocial(goSocial_);
        p.addAcademic(goAcademic_);

        p.addNote("和朋友度過了愉快的時光！");

    } else if (choice == 1) {

        p.addStress(refuseStress_);

        p.addNote("拒絕了朋友的邀約。");
    }
}

// ==================================================
// 3. Deadline 提前
// ==================================================

DeadlineEvent::DeadlineEvent(const Config& cfg)
    : base_(cfg.getInt("events.deadline.baseWeight", 10)),
      minWeek_(cfg.getInt("events.deadline.minWeek", 4)),
      rushAcademic_(cfg.getInt("events.deadline.rushAcademic", 5)),
      rushHealth_(cfg.getInt("events.deadline.rushHealth", -10)),
      skipAp_(std::max(0,
          cfg.getInt("events.deadline.skipAp", 1))),
      skipStress_(cfg.getInt("events.deadline.skipStress", 10)) {}

int DeadlineEvent::weight(const Player& p) const {

    if (p.week() < minWeek_)
        return 0;

    return boundedInt(
        static_cast<long long>(base_) +
        p.getStress() / 10
    );
}

std::vector<std::string>
DeadlineEvent::getChoices() const {

    return {
        "趕工完成作業",
        "延後其他安排，重新分配時間"
    };
}

void DeadlineEvent::applyChoice(
    int choice, Player& p) const {

    if (choice == 0) {

        p.addAcademic(rushAcademic_);
        p.addHealth(rushHealth_);

        p.addNote("終於把作業趕完了！");

    } else if (choice == 1) {

        p.useActionPoints(skipAp_);
        p.addStress(skipStress_);

        p.addNote("原本的安排被 Deadline 打亂了。");
    }
}

} // namespace campus
