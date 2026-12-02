#pragma once

#include <array>
#include <cstdint>
#include <span>

#include "hidapi.h"

struct BatteryInfo {
    uint8_t battery;
    bool charging;
    float voltage;
};

using Frame = std::array<uint8_t, 17>;

using CheckSum = uint8_t;

inline CheckSum pairCheckSum(uint8_t value) { return 0x55 - value; }

class Mouse {
    int res;
    hid_device* handle_;

    std::array<uint8_t, 300> blob{};

    Frame frame(uint8_t command, int16_t addr = 0, std::span<uint8_t> data = {},
                int8_t n = 0);

    Frame xfer(Frame frame);

   public:
    Mouse() { res = hid_init(); }
    ~Mouse() {
        hid_close(handle_);
        res = hid_exit();
    }

    void readMemory();
    uint8_t readByAddress(uint8_t addr);

    // data[0]: value
    // data[1]: value checksum. (computed via pairCheckSum())
    void writeByAddress(uint8_t addr, std::array<uint8_t, 2> data);

    void handshake();
    bool pickHandleByInterface();

    BatteryInfo getBatteryInfo();
    std::array<uint8_t, 3> getVersion();

    void setSleepTimer(uint8_t seconds);
};
