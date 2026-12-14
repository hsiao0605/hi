// ==================================================
// Player implementation
// ==================================================

#include "campus/Player.h"
#include <algorithm>
#include <climits>
#include <limits>
#include <string>
#include <utility>
#include <vector>
namespace campus {

// 1. 初始化玩家
Player::Player(int daysPerWeek)
    : daysPerWeek_(std::max(1, daysPerWeek)) {
}


// 2. 從 Config 建立玩家
Player Player::fromConfig(const Config& cfg) {
    constexpr int DEFAULT_DAYS = 5;
    constexpr int DEFAULT_ACADEMIC = 40;
    constexpr int DEFAULT_HEALTH = 80;
    constexpr int DEFAULT_STRESS = 20;
    constexpr int DEFAULT_SOCIAL = 30;
    constexpr int DEFAULT_MONEY = 500;

    Player p(cfg.getInt(
        "rules.daysPerWeek",
        DEFAULT_DAYS
    ));

    p.stats().setAcademic(
        cfg.getInt("player.academic", DEFAULT_ACADEMIC)
    );

    p.stats().setHealth(
        cfg.getInt("player.health", DEFAULT_HEALTH)
    );

    p.stats().setStress(
        cfg.getInt("player.stress", DEFAULT_STRESS)
    );

    p.stats().setSocial(
        cfg.getInt("player.social", DEFAULT_SOCIAL)
    );

    p.setMoney(
        cfg.getInt("player.money", DEFAULT_MONEY)
    );

    return p;

}

// 3. 修改金錢
void Player::addMoney(int delta) {
    int oldValue = money_;

    // 使用 long long 避免 int 加法溢位
    long long newValue =
        static_cast<long long>(money_) + delta;

    // 使用 clamp 限制金錢範圍
    newValue = std::clamp(
        newValue,
        0LL,
        static_cast<long long>(std::numeric_limits<int>::max())
        //static_cast<long long>(INT_MAX)
    );

    money_ = static_cast<int>(newValue);

    if (money_ == oldValue)
        return;
    const auto observerList = observers_;
    // 通知金錢觀察者
    for (StatsObserver* observer : observerList) {
        if (observer != nullptr) {
            observer->onStatChanged(
                "金錢", oldValue, money_
            );
        }
    }
}

// 4. 使用行動點
// [修改 6] 加強行動點數邊界檢查
void Player::useActionPoints(int n) {

    if (n <= 0)
        return;

    int availablePoints = std::max(0, actionPoints_);

    int usedPoints = std::min(
        n,
        availablePoints
    );

    actionPoints_ = availablePoints - usedPoints;
}

// 5. 移除已結算的小考
void Player::removePendingQuiz(int dueDay) {
    auto newEnd = std::remove(
        pendingQuizDays_.begin(),
        pendingQuizDays_.end(),
        dueDay
    );
    pendingQuizDays_.erase(
        newEnd,
        pendingQuizDays_.end()
    );
}

// 6. 取出並清空訊息
std::vector<std::string> Player::takeNotes() {

    std::vector<std::string> result;

    result.swap(notes_);

    return result;
}

// 7. 註冊觀察者
void Player::addObserver(StatsObserver* observer) {

    if (observer == nullptr)
        return;

    auto it = std::find(
        observers_.begin(),
        observers_.end(),
        observer
    );

    if (it != observers_.end())
        return;

    observers_.push_back(observer);

    stats_.addObserver(observer);
}


// 8. 清除觀察者
void Player::clearObservers() {
    observers_.clear();
    stats_.clearObservers();
}

// 9. 儲存目前的數值快照
StatSnapshot Player::snapshot() const {

    StatSnapshot result{

        getAcademic(),

        getHealth(),

        getStress(),

        getSocial(),

        getMoney()
    };

    return result;
}
// 10. 還原玩家進度
// [修改 3] 保留原本的 Observer
void Player::restoreProgress(Player restored) {

    std::vector<StatsObserver*> savedObservers = observers_;

    restored.clearObservers();

    *this = std::move(restored);

    for (StatsObserver* observer : savedObservers) {

        if (observer != nullptr) {
            addObserver(observer);
        }
    }
}
} // namespace campus

/*
第一個：balance.json 的欄位名稱。

你上傳的 Config.h 確認提供 getInt()，但沒有提供實際的 balance.json。

因此我在 fromConfig() 使用的：
"player.academic"
"player.health"
"rules.daysPerWeek"


目前只是暫定鍵名。預設數值有對應 Stats.h 和 Player.h，但正式的 JSON 路徑需要與同學的設定檔一致，否則會一直使用預設值。

第二個：標頭檔的 include。

你的 Player.h 使用 std::move()，建議在 Player.h 前面補上：
#include <utility>


這樣標頭檔就不必依賴其他檔案間接提供 std::move 宣告。

此外，你們的 setMoney()、Stats::setAcademic() 等直接設定函式目前不會通知 Observer；一般遊戲行動應使用 addMoney()、addAcademic() 等方法。這是目前介面的行為，之後做讀檔與 UI 更新時要一起考慮。
*/