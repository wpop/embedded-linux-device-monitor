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

    std::string telemetry;
    std::getline(device, telemetry);

    if (telemetry.empty()) {
        std::cerr << "ERROR: telemetry is empty" << std::endl;
        return 1;
    }

    std::cout << "Telemetry: " << telemetry << std::endl;

    return 0;
}
