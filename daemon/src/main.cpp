#include "embedded_monitor/AlarmEvaluator.h"
#include "embedded_monitor/LuaRuleEngine.h"
#include "embedded_monitor/Telemetry.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

const char* kDevicePath = "/dev/embedded_monitor";
const char* kDefaultRulesFilePath = "rules/alarm_rules.lua";

const char* kTestAlarmTelemetry =
    "temperature=85 voltage=3.31 current=0.52 status=HOT";

struct CommandLineOptions {
    bool show_help = false;
    bool test_alarm = false;
    std::string rules_file_path = kDefaultRulesFilePath;
};

void printHelp()
{
    std::cout << "Usage:" << std::endl;
    std::cout << "  embedded-monitor-daemon [--rules <file>] [--test-alarm]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  --rules <file>   Path to Lua alarm rules file" << std::endl;
    std::cout << "  --test-alarm     Run built-in alarm test telemetry" << std::endl;
    std::cout << "  --help           Show this help message" << std::endl;
}

CommandLineOptions parseCommandLineOptions(int argc, char* argv[])
{
    CommandLineOptions options;

    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];

        if (argument == "--help") {
            options.show_help = true;
            continue;
        }

        if (argument == "--test-alarm") {
            options.test_alarm = true;
            continue;
        }

        if (argument == "--rules") {
            if (i + 1 >= argc) {
                throw std::runtime_error("missing value after --rules");
            }

            options.rules_file_path = argv[++i];
            continue;
        }

        throw std::runtime_error("unknown argument: " + argument);
    }

    return options;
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
    try {
        const CommandLineOptions options = parseCommandLineOptions(argc, argv);

        if (options.show_help) {
            printHelp();
            return 0;
        }

        std::cout << "embedded-monitor-daemon started" << std::endl;

        const embedded_monitor::RuleThresholds thresholds =
            embedded_monitor::loadRuleThresholds(options.rules_file_path);

        std::cout << "Rules file: " << options.rules_file_path << std::endl;
        printRuleThresholds(thresholds);

        if (options.test_alarm) {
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
