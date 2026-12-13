
#include "campus/ActionFactory.h"
#include "campus/Actions.h"
#include <utility>

namespace campus {

// 1. 註冊六種行動
ActionFactory::ActionFactory(
    const Config& cfg, Rng& rng) {

    registerAction("study", [cfg] {
        return std::make_unique<StudyAction>(
            cfg, makeStudyStrategy(cfg));
    });

    registerAction("lateNight", [cfg] {
        return std::make_unique<LateNightStudyAction>(cfg);
    });

    registerAction("sleep", [cfg] {
        return std::make_unique<SleepAction>(cfg);
    });

    registerAction("work", [cfg] {
        return std::make_unique<WorkAction>(cfg);
    });

    registerAction("club", [cfg, &rng] {
        return std::make_unique<ClubAction>(cfg, rng);
    });

    registerAction("play", [cfg] {
        return std::make_unique<PlayAction>(cfg);
    });
}

// 2. 建立指定行動
std::unique_ptr<Action> ActionFactory::create(
    const std::string& id) const {

    const auto it = creators_.find(id);

    if (it == creators_.end()) {
        return nullptr;
    }

    return it->second();
}

// 3. 依照順序建立所有行動
std::vector<std::unique_ptr<Action>>
ActionFactory::createAll() const {

    std::vector<std::unique_ptr<Action>> result;

    for (const auto& id : order_) {
        result.push_back(create(id));
    }

    return result;
}

// 4. 註冊新行動
void ActionFactory::registerAction(
    const std::string& id,
    std::function<std::unique_ptr<Action>()> creator) {

    if (id.empty() || !creator) {
        return;
    }

    if (creators_.find(id) == creators_.end()) {
        order_.push_back(id);
    }

    creators_[id] = std::move(creator);
}

} // namespace campus
