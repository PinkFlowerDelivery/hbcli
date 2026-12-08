#pragma once

#include <hidapi.h>

#include <cstdint>
#include <string>
#include <vector>

namespace Devices::hid {

class HIDHandle {
    int32_t res;
    hid_device* handle_;

   public:
    HIDHandle() = default;

    HIDHandle(const HIDHandle&) = delete;
    HIDHandle& operator=(const HIDHandle&) = delete;

    HIDHandle(HIDHandle&& other) : handle_(other.handle_) {}
    HIDHandle& operator=(HIDHandle&& other) {
        if (this == &other) {
            return *this;
        }

        handle_ = other.handle_;

        return *this;
    }

    void init(std::wstring serialNumber = {});
    bool send(std::vector<uint8_t>& data);
    std::vector<uint8_t> read(int32_t timeoutMs);

    std::wstring getDeviceName();

    ~HIDHandle();
};

}  // namespace Devices::hid
