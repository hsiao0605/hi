#pragma once
// 七種結局(順序依提案的表格)。門檻從 balance.json 讀取。
#include "campus/Config.h"
#include "campus/Ending.h"

namespace campus {

// 1 過勞住院(提早):健康降到 0
class HospitalEnding : public Ending {
public:
    bool isMatch(const Player& p) const override { return p.getHealth() <= 0; }
    int order() const override { return 1; }
    EndingType type() const override { return EndingType::Early; }
    std::string getTitle() const override { return "過勞住院"; }
    std::string getDescription() const override { return "你的身體撐不住了,被救護車送進醫院。學期就此中斷……"; }
};

// 2 崩潰休學(提早):壓力連續兩週維持 100
class BurnoutEnding : public Ending {
public:
    explicit BurnoutEnding(const Config& cfg) : weeks_(cfg.getInt("endings.burnoutWeeks", 2)) {}
    bool isMatch(const Player& p) const override { return p.maxStressWeeks() >= weeks_; }
    int order() const override { return 2; }
    EndingType type() const override { return EndingType::Early; }
    std::string getTitle() const override { return "崩潰休學"; }
    std::string getDescription() const override { return "壓力長期爆表,你決定先休學好好調整自己。"; }
private:
    int weeks_;
};

// 3 被當退學(期末):學業 < 40
class DropoutEnding : public Ending {
public:
    explicit DropoutEnding(const Config& cfg) : limit_(cfg.getInt("endings.dropoutAcademic", 40)) {}
    bool isMatch(const Player& p) const override { return p.getAcademic() < limit_; }
    int order() const override { return 3; }
    EndingType type() const override { return EndingType::Final; }
    std::string getTitle() const override { return "被當退學"; }
    std::string getDescription() const override { return "成績單上一片紅字,你收到了退學通知書。"; }
private:
    int limit_;
};

// 4 學霸畢業(期末):學業 >= 85 且壓力 < 60
class TopStudentEnding : public Ending {
public:
    explicit TopStudentEnding(const Config& cfg)
        : minAcademic_(cfg.getInt("endings.topAcademic", 85)),
          maxStress_(cfg.getInt("endings.topMaxStress", 60)) {}
    bool isMatch(const Player& p) const override {
        return p.getAcademic() >= minAcademic_ && p.getStress() < maxStress_;
    }
    int order() const override { return 4; }
    EndingType type() const override { return EndingType::Final; }
    std::string getTitle() const override { return "學霸畢業"; }
    std::string getDescription() const override { return "全班第一!教授親自問你要不要進實驗室。"; }
private:
    int minAcademic_, maxStress_;
};

// 5 社交達人(期末):社交 >= 85 且學業及格
class SocialStarEnding : public Ending {
public:
    explicit SocialStarEnding(const Config& cfg)
        : minSocial_(cfg.getInt("endings.socialMin", 85)),
          pass_(cfg.getInt("endings.passAcademic", 60)) {}
    bool isMatch(const Player& p) const override {
        return p.getSocial() >= minSocial_ && p.getAcademic() >= pass_;
    }
    int order() const override { return 5; }
    EndingType type() const override { return EndingType::Final; }
    std::string getTitle() const override { return "社交達人"; }
    std::string getDescription() const override { return "全校都認識你,畢業典禮上朋友多到拍不完合照。"; }
private:
    int minSocial_, pass_;
};

// 6 平衡人生(期末):學業、健康、社交都 >= 55,壓力 <= 45
class BalancedEnding : public Ending {
public:
    explicit BalancedEnding(const Config& cfg)
        : min_(cfg.getInt("endings.balancedMin", 55)),
          maxStress_(cfg.getInt("endings.balancedMaxStress", 45)) {}
    bool isMatch(const Player& p) const override {
        return p.getAcademic() >= min_ && p.getHealth() >= min_ &&
               p.getSocial() >= min_ && p.getStress() <= maxStress_;
    }
    int order() const override { return 6; }
    EndingType type() const override { return EndingType::Final; }
    std::string getTitle() const override { return "平衡人生"; }
    std::string getDescription() const override { return "讀書、運動、朋友都顧到了,這才是大學生活的理想樣子。"; }
private:
    int min_, maxStress_;
};

// 7 平凡畢業(期末):以上都不符合時的預設結局
class OrdinaryEnding : public Ending {
public:
    bool isMatch(const Player&) const override { return true; }
    int order() const override { return 7; }
    EndingType type() const override { return EndingType::Final; }
    std::string getTitle() const override { return "平凡畢業"; }
    std::string getDescription() const override { return "沒有特別亮眼,也沒有出大問題,平平安安地升上下一學期。"; }
};

}  // namespace campus
