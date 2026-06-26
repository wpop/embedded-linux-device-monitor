#include "embedded_monitor/Telemetry.h"

#include <map>
#include <sstream>
#include <string>

namespace embedded_monitor {

Telemetry parseTelemetry(const std::string& line)
{
    std::map<std::string, std::string> fields;

    std::istringstream stream(line);
    std::string token;

    while (stream >> token) {
        const auto separator_pos = token.find('=');
        if (separator_pos == std::string::npos) {
            continue;
        }

        const std::string key = token.substr(0, separator_pos);
        const std::string value = token.substr(separator_pos + 1);

        fields[key] = value;
    }

    Telemetry telemetry;
    telemetry.temperature = fields["temperature"];
    telemetry.voltage = fields["voltage"];
    telemetry.current = fields["current"];
    telemetry.status = fields["status"];

    return telemetry;
}

}  // namespace embedded_monitor
