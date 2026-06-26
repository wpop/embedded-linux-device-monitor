#pragma once

#include "embedded_monitor/Telemetry.h"

#include <string>

namespace embedded_monitor {

struct AlarmResult {
    bool active = false;
    std::string message;
};

AlarmResult evaluateAlarm(const Telemetry& telemetry);

}  // namespace embedded_monitor
