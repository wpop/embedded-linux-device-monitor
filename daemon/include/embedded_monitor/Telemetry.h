#pragma once

#include <string>

namespace embedded_monitor {

struct Telemetry {
    std::string temperature;
    std::string voltage;
    std::string current;
    std::string status;
};

Telemetry parseTelemetry(const std::string& line);

}  // namespace embedded_monitor
