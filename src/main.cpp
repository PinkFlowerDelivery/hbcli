#include <fmt/base.h>
#include <hidapi.h>

#include "mouse.h"

int main(int32_t argc, char* argv[]) {
    Mouse mouse{};
    mouse.pickHandleByInterface();
    mouse.handshake();
    auto btr = mouse.getBatteryInfo();
    fmt::println("Battery: {}", btr.battery);
    fmt::println("Battery is charging: {}", btr.charging);
    fmt::println("Battery Voltage: {:.2f} V", btr.voltage);
    auto version = mouse.getVersion();

    fmt::print("Version: 0x");
    for (int i = 0; i < 2; i++) {
        fmt::print("{:x}", version[i]);
    };
    fmt::println("");

    mouse.readMemory();

    return 0;
}
