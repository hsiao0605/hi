// 數值平衡模擬器:用不同「玩家策略」(機器人)自動玩很多局,統計各結局出現的比例。
// 用法: simulate [--runs N] [--config balance.json] [--seed N]
// 用途:調整 balance.json 之後,確認每種結局都有機會出現、沒有哪個太容易。
#include <cstdlib>
#include <functional>
#include <iostream>
#include <iomanip>
#include <map>
#include <string>
#include "campus/GameEngine.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace campus;
// 機器人介面:不輸出任何畫面,行動由 policy 決定
class BotUI : public IUserInterface {
public:
    using Policy = std::function<int(const Player&, const std::vector<const Action*>&, Rng&)>;
    BotUI(Policy policy, Rng& rng) : policy_(std::move(policy)), rng_(rng) {}

    void onStatChanged(const std::string&, int, int) override {}
    MainMenuChoice showMainMenu(bool) override { return MainMenuChoice::NewGame; }
    void showMessage(const std::string&) override {}
    void showDayStart(const Player&) override {}
    void showEvent(const GameEvent&) override {}
    int chooseEventOption(const GameEvent& e) override {
        return rng_.range(0, static_cast<int>(e.getChoices().size()) - 1);
    }
    int chooseAction(const Player& p, const std::vector<const Action*>& a) override {
        return policy_(p, a, rng_);
    }
    void showEvening(const Player&) override {}
    void showWeekSummary(const Player&, const StatSnapshot&) override {}
    void showEnding(const Ending&, const Player&) override {}

private:
    Policy policy_;
    Rng& rng_;
};
// 找到名稱對應的行動索引
static int idx(const std::vector<const Action*>& a, const std::string& name) {
    for (size_t i = 0; i < a.size(); ++i) if (a[i]->getName() == name) return static_cast<int>(i);
    return -1;
}
static int pickIfOk(const Player& p, const std::vector<const Action*>& a, const std::string& name) {
    int i = idx(a, name);
    return (i >= 0 && a[i]->canDo(p)) ? i : kEndDay;
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int runs = 2000;
    unsigned seed = 12345;
    std::string cfgPath = "balance.json";
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--runs" && i + 1 < argc) runs = std::atoi(argv[++i]);
        else if (a == "--config" && i + 1 < argc) cfgPath = argv[++i];
        else if (a == "--seed" && i + 1 < argc) seed = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 10));
    }
    bool ok = false;
    Config cfg = Config::fromFile(cfgPath, &ok);
    std::cout << "設定檔:" << (ok ? cfgPath : "(內建預設值)") << ",每種策略 " << runs << " 局\n\n";

    std::map<std::string, BotUI::Policy> policies;

    policies["隨機亂玩"] = [](const Player& p, const std::vector<const Action*>& a, Rng& r) {
        int i = r.range(0, static_cast<int>(a.size()) - 1);
        return a[i]->canDo(p) ? i : kEndDay;
    };
    policies["只讀書"] = [](const Player& p, const std::vector<const Action*>& a, Rng&) {
        return pickIfOk(p, a, "讀書") == kEndDay ? pickIfOk(p, a, "睡覺") : pickIfOk(p, a, "讀書");
    };
    policies["只熬夜"] = [](const Player& p, const std::vector<const Action*>& a, Rng&) {
        int i = pickIfOk(p, a, "熬夜讀電子學");
        return i != kEndDay ? i : pickIfOk(p, a, "睡覺");
    };
    // 會看狀態的「均衡玩家」:先顧健康與壓力,再補最缺的那一項,目標是各項都剛好過 60 左右
    policies["平衡策略"] = [](const Player& p, const std::vector<const Action*>& a, Rng&) {
        if (p.getHealth() < 50 || p.getStress() > 45) {
            int s = (p.getStress() > 45 && p.getMoney() >= 100 && p.getHealth() >= 50)
                        ? pickIfOk(p, a, "出去玩") : pickIfOk(p, a, "睡覺");
            if (s != kEndDay) return s;
        }
        int ac = p.getAcademic(), so = p.getSocial();
        if (ac < 65 && ac <= so) { int i = pickIfOk(p, a, "讀書"); if (i != kEndDay) return i; }
        if (so < 65) { int i = pickIfOk(p, a, "參加社團"); if (i != kEndDay) return i; }
        if (ac < 65) { int i = pickIfOk(p, a, "讀書"); if (i != kEndDay) return i; }
        if (p.getMoney() < 150) { int i = pickIfOk(p, a, "打工"); if (i != kEndDay) return i; }
        return pickIfOk(p, a, "睡覺");
    };
        // 偏學業:不夠 85 就拚命讀,壓力太高才睡
    policies["學霸策略"] = [](const Player& p, const std::vector<const Action*>& a, Rng&) {
        if (p.getHealth() < 35 || p.getStress() > 60) {
            int s = pickIfOk(p, a, "睡覺");
            if (s != kEndDay) return s;
        }
        int i = pickIfOk(p, a, "讀書");
        return i != kEndDay ? i : pickIfOk(p, a, "睡覺");
    };
    // 偏社交
    policies["社交策略"] = [](const Player& p, const std::vector<const Action*>& a, Rng&) {
        if (p.getHealth() < 35 || p.getStress() > 70) {
            int s = pickIfOk(p, a, "睡覺");
            if (s != kEndDay) return s;
        }
        if (p.getAcademic() < 62) { int i = pickIfOk(p, a, "讀書"); if (i != kEndDay) return i; }
        if (p.getMoney() >= 100 && p.getSocial() < 95) { int i = pickIfOk(p, a, "出去玩"); if (i != kEndDay) return i; }
        int i = pickIfOk(p, a, "參加社團");
        if (i != kEndDay) return i;
        i = pickIfOk(p, a, "打工");
        return i != kEndDay ? i : pickIfOk(p, a, "睡覺");
    };
      for (const auto& [name, policy] : policies) {
        std::map<std::string, int> count;
        Rng rng(seed);
        for (int r = 0; r < runs; ++r) {
            BotUI bot(policy, rng);
            SaveManager save("");
            GameEngine engine(cfg, bot, rng, save);
            engine.startNewGame();
            const Ending* e = engine.play();
            count[e ? e->getTitle() : "(中途離開)"]++;
        }
        std::cout << "== 策略:" << name << " ==\n";
        for (const auto& [title, n] : count)
            std::cout << "  " << std::left << std::setw(14) << title << std::right << std::setw(6) << n
                      << "  (" << std::fixed << std::setprecision(1) << 100.0 * n / runs << "%)\n";
        std::cout << "\n";
    }
    return 0;
}
