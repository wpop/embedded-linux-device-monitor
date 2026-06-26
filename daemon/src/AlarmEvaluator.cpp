#include "embedded_monitor/AlarmEvaluator.h"

#include <cstdlib>

namespace embedded_monitor {

namespace {

const double kTemperatureAlarmThreshold = 70.0;

double toDoubleOrZero(const std::string& value)
{
    try {
        return std::stod(value);
    } catch (...) {
        return 0.0;
    }
}

}  // namespace

AlarmResult evaluateAlarm(const Telemetry& telemetry)
{
    const double temperature = toDoubleOrZero(telemetry.temperature);

    AlarmResult result;

    if (temperature > kTemperatureAlarmThreshold) {
        result.active = true;
        result.message = "Temperature is above threshold";
        return result;
    }

    result.active = false;
    result.message = "OK";
    return result;
}

}  // namespace embedded_monitor
