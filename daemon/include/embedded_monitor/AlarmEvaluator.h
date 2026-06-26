#pragma once

#include "embedded_monitor/LuaRuleEngine.h"
#include "embedded_monitor/Telemetry.h"

#include <string>

namespace embedded_monitor {

struct AlarmResult {
    bool active = false;
    std::string message;
};

AlarmResult evaluateAlarm(const Telemetry& telemetry,
                          const RuleThresholds& thresholds);

}  // namespace embedded_monitor
