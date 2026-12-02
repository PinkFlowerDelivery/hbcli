#pragma once

#include "device.hpp"

class HM47 final : public IMouseDevice {
    void handshake() override;

    std::string getName() override;
    Version getVersion() override;
    BatteryState getBatteryState() override;

    void setSleepTimer(uint8_t seconds) override;
    void getSleepTimer() override;
};
