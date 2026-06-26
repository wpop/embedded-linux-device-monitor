#pragma once

#include <string>

namespace embedded_monitor {

struct RuleThresholds {
    double temperature_max = 70.0;
    double voltage_min = 3.0;
    double voltage_max = 3.6;
    double current_max = 1.0;
};

RuleThresholds loadRuleThresholds(const std::string& rules_file_path);

}  // namespace embedded_monitor
