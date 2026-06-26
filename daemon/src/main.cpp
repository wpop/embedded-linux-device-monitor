#include "embedded_monitor/AlarmEvaluator.h"
#include "embedded_monitor/Telemetry.h"

#include <fstream>
#include <iostream>
#include <string>

namespace {

const char* kDevicePath = "/dev/embedded_monitor";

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

    std::string telemetry_line;
    std::getline(device, telemetry_line);

    if (telemetry_line.empty()) {
        std::cerr << "ERROR: telemetry is empty" << std::endl;
        return 1;
    }

    std::cout << "Raw telemetry: " << telemetry_line << std::endl;

    const embedded_monitor::Telemetry telemetry =
        embedded_monitor::parseTelemetry(telemetry_line);

    std::cout << "Temperature: " << telemetry.temperature << std::endl;
    std::cout << "Voltage: " << telemetry.voltage << std::endl;
    std::cout << "Current: " << telemetry.current << std::endl;
    std::cout << "Status: " << telemetry.status << std::endl;

    const embedded_monitor::AlarmResult alarm =
        embedded_monitor::evaluateAlarm(telemetry);

    std::cout << "Alarm: " << (alarm.active ? "ACTIVE" : "OK") << std::endl;
    std::cout << "Alarm message: " << alarm.message << std::endl;

    return 0;
}
