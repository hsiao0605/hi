
#include "campus/Actions.h"
#include <algorithm>
#include <utility>

namespace campus {

// 共用的行動成本設定
namespace {

int actionCost(const Config& cfg,
               const std::string& id) {
    return std::max(
        1, cfg.getInt("actions." + id + ".cost", 1)
    );
}

}

// ==================================================
// 1. 讀書
// ==================================================

StudyAction::StudyAction(
    const Config& cfg,
    std::unique_ptr<StudyStrategy> strategy)
    : Action("讀書", actionCost(cfg, "study")),
      academic_(cfg.getInt("actions.study.academic", 8)),
      stress_(cfg.getInt("actions.study.stress", 5)),
      health_(cfg.getInt("actions.study.health", -3)),
      strategy_(std::move(strategy)) {

    if (!strategy_) {
        strategy_ = makeStudyStrategy(cfg);
    }
}

std::string StudyAction::describe() const {
    return formatEffects({
        {"學業", academic_},
        {"壓力", stress_},
        {"健康", health_}
    }) + "（實際學業增量依讀書策略）";
}

void StudyAction::apply(Player& p) {
    p.addAcademic(
        strategy_->academicGain(p, academic_)
    );

    p.addStress(stress_);
    p.addHealth(health_);
}

// ==================================================
// 2. 熬夜讀電子學
// ==================================================

LateNightStudyAction::LateNightStudyAction(
    const Config& cfg)
    : Action("熬夜讀電子學",
             actionCost(cfg, "lateNight"), 0),
      academic_(cfg.getInt("actions.lateNight.academic", 15)),
      stress_(cfg.getInt("actions.lateNight.stress", 12)),
      health_(cfg.getInt("actions.lateNight.health", -10)),
      needHealth_(std::clamp(
          cfg.getInt("actions.lateNight.minHealth", 30),
          0, 100
      )),
      streakPenalty_(std::max(
          0, cfg.getInt("actions.lateNight.streakPenalty", 5)
      )) {}

bool LateNightStudyAction::canDo(
    const Player& p) const {

    return Action::canDo(p) &&
           p.getHealth() >= needHealth_;
}

std::string LateNightStudyAction::describe() const {
    return formatEffects({
        {"學業", academic_},
        {"壓力", stress_},
        {"健康", health_}
    }) + "（前兩天皆熬夜時額外扣健康 "
       + std::to_string(streakPenalty_) + "）";
}

void LateNightStudyAction::apply(Player& p) {
    p.addAcademic(academic_);
    p.addStress(stress_);
    p.addHealth(health_);

    if (p.lateNightStreak() >= 2) {
        p.addHealth(-streakPenalty_);
        p.addNote("連續熬夜，健康額外下降！");
    }

    p.setLateNightToday(true);
}

// ==================================================
// 3. 睡覺
// ==================================================

SleepAction::SleepAction(const Config& cfg)
    : Action("睡覺", actionCost(cfg, "sleep"), 0),
      health_(cfg.getInt("actions.sleep.health", 15)),
      stress_(cfg.getInt("actions.sleep.stress", -10)) {}

bool SleepAction::canDo(const Player& p) const {
    return Action::canDo(p);
}

std::string SleepAction::describe() const {
    return formatEffects({
        {"健康", health_},
        {"壓力", stress_}
    });
}

void SleepAction::apply(Player& p) {
    p.addHealth(health_);
    p.addStress(stress_);
}

// ==================================================
// 4. 打工
// ==================================================

WorkAction::WorkAction(const Config& cfg)
    : Action("打工", actionCost(cfg, "work")),
      money_(cfg.getInt("actions.work.money", 150)),
      health_(cfg.getInt("actions.work.health", -8)),
      stress_(cfg.getInt("actions.work.stress", 6)) {}

std::string WorkAction::describe() const {
    return formatEffects({
        {"金錢", money_},
        {"健康", health_},
        {"壓力", stress_}
    });
}

void WorkAction::apply(Player& p) {
    p.addMoney(money_);
    p.addHealth(health_);
    p.addStress(stress_);
}

// ==================================================
// 5. 參加社團
// ==================================================

ClubAction::ClubAction(const Config& cfg, Rng& rng)
    : Action("參加社團", actionCost(cfg, "club")),
      social_(cfg.getInt("actions.club.social", 10)),
      stress_(cfg.getInt("actions.club.stress", -4)),
      health_(cfg.getInt("actions.club.health", -5)),
      bonusSocial_(cfg.getInt("actions.club.bonusSocial", 5)),
      eventChance_(cfg.getDouble(
          "actions.club.eventChance", 0.25
      )),
      rng_(rng) {}

std::string ClubAction::describe() const {
    return formatEffects({
        {"社交", social_},
        {"壓力", stress_},
        {"健康", health_}
    }) + "（有機會獲得額外社交加成）";
}

void ClubAction::apply(Player& p) {
    p.addSocial(social_);
    p.addStress(stress_);
    p.addHealth(health_);

    if (rng_.chance(eventChance_)) {
        p.addSocial(bonusSocial_);
        p.addNote("在社團認識了新朋友！");
    }
}

// ==================================================
// 6. 出去玩
// ==================================================

PlayAction::PlayAction(const Config& cfg)
    : Action("出去玩", actionCost(cfg, "play")),
      social_(cfg.getInt("actions.play.social", 12)),
      stress_(cfg.getInt("actions.play.stress", -12)),
      academic_(cfg.getInt("actions.play.academic", -4)),
      money_(std::min(
          0, cfg.getInt("actions.play.money", -100)
      )) {}

bool PlayAction::canDo(const Player& p) const {
    return Action::canDo(p) &&
           static_cast<long long>(p.getMoney()) + money_ >= 0;
}

std::string PlayAction::describe() const {
    return formatEffects({
        {"社交", social_},
        {"壓力", stress_},
        {"學業", academic_},
        {"金錢", money_}
    });
}

void PlayAction::apply(Player& p) {
    p.addMoney(money_);
    p.addSocial(social_);
    p.addStress(stress_);
    p.addAcademic(academic_);
}

} // namespace campus
