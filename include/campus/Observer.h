#pragma once
// Observer 模式:數值一變就通知介面更新,遊戲邏輯不用直接呼叫顯示程式。
#include <string>

namespace campus {

class StatsObserver {
public:
    virtual ~StatsObserver() = default;
    // label 例如 "學業"、"健康"、"金錢"
    virtual void onStatChanged(const std::string& label, int oldValue, int newValue) = 0;
};

}  // namespace campus
