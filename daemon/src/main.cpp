#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

namespace {

const char* kDevicePath = "/dev/embedded_monitor";

std::map<std::string, std::string> parseTelemetry(const std::string& line)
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

    return fields;
}

}  // namespace

int main()
{
    std::cout << "embedded-monitor-daemon started" << std::endl;

    std::ifstream device(kDevicePath);
    if (!device) {
        std::cerr << "ERROR: failed to open device: " << kDevicePath << std::endl;
        std::cerr << "Hint: run ./scripts/load_module.sh first" << std::endl;
        return 1;
    }

    std::string telemetry;
    std::getline(device, telemetry);

    if (telemetry.empty()) {
        std::cerr << "ERROR: telemetry is empty" << std::endl;
        return 1;
    }

    std::cout << "Raw telemetry: " << telemetry << std::endl;

    const auto fields = parseTelemetry(telemetry);

    std::cout << "Temperature: " << fields.at("temperature") << std::endl;
    std::cout << "Voltage: " << fields.at("voltage") << std::endl;
    std::cout << "Current: " << fields.at("current") << std::endl;
    std::cout << "Status: " << fields.at("status") << std::endl;

    return 0;
}
