#include "embedded_monitor/AlarmEvaluator.h"

#include <cstdlib>
#include <string>

namespace embedded_monitor {

namespace {

double toDoubleOrZero(const std::string& value)
{
    try {
        return std::stod(value);
    } catch (...) {
        return 0.0;
    }
}

}  // namespace

AlarmResult evaluateAlarm(const Telemetry& telemetry,
                          const RuleThresholds& thresholds)
{
    const double temperature = toDoubleOrZero(telemetry.temperature);
    const double voltage = toDoubleOrZero(telemetry.voltage);
    const double current = toDoubleOrZero(telemetry.current);

    AlarmResult result;

    if (temperature > thresholds.temperature_max) {
        result.active = true;
        result.message = "Temperature is above threshold";
        return result;
    }

    if (voltage < thresholds.voltage_min) {
        result.active = true;
        result.message = "Voltage is below threshold";
        return result;
    }

    if (voltage > thresholds.voltage_max) {
        result.active = true;
        result.message = "Voltage is above threshold";
        return result;
    }

    if (current > thresholds.current_max) {
        result.active = true;
        result.message = "Current is above threshold";
        return result;
    }

    result.active = false;
    result.message = "OK";
    return result;
}

}  // namespace embedded_monitor
