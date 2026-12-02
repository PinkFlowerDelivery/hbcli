#include "mouse.h"

#include <fmt/base.h>
#include <hidapi.h>

#include <array>
#include <cstdint>
#include <initializer_list>
#include <span>

// rawVoltage * 10 ^ -3
float millivoltsToVolts(int32_t rawVoltage) {
    return static_cast<float>(rawVoltage) * (1.0f / 1000.0f);
}

Frame Mouse::frame(uint8_t command, int16_t addr, std::span<uint8_t> data,
                   int8_t n) {
    Frame frame{};
    frame[0] = 0x8;
    frame[1] = command;
    frame[2] = 0;
    frame[3] = addr >> 8;
    frame[4] = addr & 0xFF;
    frame[5] = n;

    // REPORT = 8
    int64_t s = 8;

    for (int i = 0; i < data.size(); i++) {
        frame[i + 6] = data[i];
    }

    // checksum
    // (0x55 - (0x08 + sum(first 15 data bytes))) & 0xFF
    for (int i = 1; i < 16; i++) {
        s += frame[i];
    }

    frame[16] = (0x55 - s) & 255;

    return frame;
}

Frame Mouse::xfer(Frame frame) {
    res = hid_write(handle_, frame.data(), frame.size());

    if (res == -1) {
        fmt::println("Failed to send frame.");
        return {};
    }

    Frame response;

    res = hid_read(handle_, response.data(), response.size());

    if (res == -1) {
        fmt::println("Failed to read frame.");
        return {};
    }

    return response;
}

void Mouse::handshake() { xfer(frame(0x03)); };

bool Mouse::pickHandleByInterface() {
    // 0xa200 - usb
    // 0xa202 - 24G
    for (uint16_t pid : {uint16_t{0xa202}, uint16_t{0xa200}}) {
        hid_device_info* devs = hid_enumerate(0x379a, pid);
        for (hid_device_info* cur = devs; cur != nullptr; cur = cur->next) {
            if (cur->interface_number == 1) {
                handle_ = hid_open_path(cur->path);
                break;
            }
        }
        hid_free_enumeration(devs);
        if (handle_) {
            return true;
        }
    }

    fmt::println("Config handle isn't initialized");
    return false;
}

BatteryInfo Mouse::getBatteryInfo() {
    Frame response = xfer(frame(0x04));

    BatteryInfo batteryInfo{
        .battery = response[6],
        .charging = response[7] ? true : false,
        .voltage = millivoltsToVolts((response[8] << 8) | response[9]),
    };

    return batteryInfo;
}

std::array<uint8_t, 3> Mouse::getVersion() {
    Frame response = xfer(frame(0x12));

    return {response[6], response[7], response[8]};
}

void Mouse::readMemory() {
    static int16_t CONFIG_END = 0xc0;
    for (int16_t i = 0; i < CONFIG_END; i += 10) {
        Frame response = xfer(frame(0x08, i, {}, 10));

        for (int j = 0; j < 10; j++) {
            blob[i + j] = response[6 + j];
        }
    }
}

uint8_t Mouse::readByAddress(uint8_t addr) { return blob[addr]; }

void Mouse::writeByAddress(uint8_t addr, std::array<uint8_t, 2> data) {
    xfer(frame(0x7, addr, data, data.size()));

    for (int32_t i = 0; i < data.size(); i++) {
        blob[i + addr] = data[i];
    }
};

// Addr 0xAD
// 1 = 10s
void Mouse::setSleepTimer(uint8_t seconds) {
    writeByAddress(0xad, {seconds, pairCheckSum(seconds)});
}
