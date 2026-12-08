#include <fmt/base.h>
#include <fmt/xchar.h>
#include <hidapi.h>

#include "hid.hpp"

int main(int32_t argc, char* argv[]) {
    Devices::hid::HIDHandle hid;
    hid.init();

    fmt::println(L"Device name: {}", hid.getDeviceName());

    return 0;
}
