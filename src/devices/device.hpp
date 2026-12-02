#pragma once

#include <cstdint>
#include <optional>
#include <string>

struct Version {
    uint16_t major = 0;
    uint16_t minor = 0;
    uint16_t patch = 0;
    std::optional<std::string> raw;
};

struct BatteryState {
    uint8_t battery;
    std::optional<bool> isCharnging;
    std::optional<uint8_t> voltage;
};

class IMouseDevice {
   public:
    virtual void handshake();

    virtual std::string getName() = 0;
    virtual Version getVersion() = 0;
    virtual BatteryState getBatteryState() = 0;

    virtual void setSleepTimer(uint8_t seconds) = 0;
    virtual void getSleepTimer() = 0;

    virtual ~IMouseDevice() = default;
};
