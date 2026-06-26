#include "embedded_monitor/AlarmEvaluator.h"
#include "embedded_monitor/LuaRuleEngine.h"
#include "embedded_monitor/Telemetry.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

const char* kDevicePath = "/dev/embedded_monitor";
const char* kRulesFilePath = "rules/alarm_rules.lua";

const char* kTestAlarmTelemetry =
    "temperature=85 voltage=3.31 current=0.52 status=HOT";

bool isTestAlarmMode(int argc, char* argv[])
{
    return argc > 1 && std::string(argv[1]) == "--test-alarm";
}

std::string readTelemetryFromDevice()
{
    std::ifstream device(kDevicePath);
    if (!device) {
        throw std::runtime_error("failed to open device");
    }

    std::string telemetry_line;
    std::getline(device, telemetry_line);

    return telemetry_line;
}

void printRuleThresholds(const embedded_monitor::RuleThresholds& thresholds)
{
    std::cout << "Lua rules:" << std::endl;
    std::cout << "  temperature_max: " << thresholds.temperature_max << std::endl;
    std::cout << "  voltage_min: " << thresholds.voltage_min << std::endl;
    std::cout << "  voltage_max: " << thresholds.voltage_max << std::endl;
    std::cout << "  current_max: " << thresholds.current_max << std::endl;
}

void printTelemetryAndAlarm(const std::string& telemetry_line,
                            const embedded_monitor::RuleThresholds& thresholds)
{
    if (telemetry_line.empty()) {
        throw std::runtime_error("telemetry is empty");
    }

    std::cout << "Raw telemetry: " << telemetry_line << std::endl;

    const embedded_monitor::Telemetry telemetry =
        embedded_monitor::parseTelemetry(telemetry_line);

    std::cout << "Temperature: " << telemetry.temperature << std::endl;
    std::cout << "Voltage: " << telemetry.voltage << std::endl;
    std::cout << "Current: " << telemetry.current << std::endl;
    std::cout << "Status: " << telemetry.status << std::endl;

    const embedded_monitor::AlarmResult alarm =
        embedded_monitor::evaluateAlarm(telemetry, thresholds);

    std::cout << "Alarm: " << (alarm.active ? "ACTIVE" : "OK") << std::endl;
    std::cout << "Alarm message: " << alarm.message << std::endl;
}

}  // namespace

int main(int argc, char* argv[])
{
    std::cout << "embedded-monitor-daemon started" << std::endl;

    try {
        const embedded_monitor::RuleThresholds thresholds =
            embedded_monitor::loadRuleThresholds(kRulesFilePath);

        printRuleThresholds(thresholds);

        if (isTestAlarmMode(argc, argv)) {
            std::cout << "Mode: test alarm" << std::endl;
            printTelemetryAndAlarm(kTestAlarmTelemetry, thresholds);
            return 0;
        }

        const std::string telemetry_line = readTelemetryFromDevice();
        printTelemetryAndAlarm(telemetry_line, thresholds);
    } catch (const std::exception& error) {
        std::cerr << "ERROR: " << error.what() << std::endl;
        std::cerr << "Hint: run from project root and load the kernel module if needed" << std::endl;
        return 1;
    }

    return 0;
}
