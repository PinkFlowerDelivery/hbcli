#pragma once

#include <hidapi.h>

#include <cstdint>
#include <string>
#include <vector>

namespace Devices::hid {

class HIDHandle {
    int32_t res;
    hid_device* handle_ = nullptr;

   public:
    HIDHandle() = default;

    HIDHandle(const HIDHandle&) = delete;
    HIDHandle& operator=(const HIDHandle&) = delete;

    HIDHandle(HIDHandle&& other) : handle_(other.handle_) {
        other.handle_ = nullptr;
    }
    HIDHandle& operator=(HIDHandle&& other) {
        if (this == &other) {
            return *this;
        }

        if (handle_ != nullptr) {
            hid_close(handle_);
        }

        handle_ = other.handle_;
        other.handle_ = nullptr;

        return *this;
    }

    void init(std::wstring serialNumber = {});
    bool send(const std::vector<uint8_t>& data);
    std::vector<uint8_t> read(int32_t timeoutMs);

    std::wstring getDeviceName();

    ~HIDHandle();
};

}  // namespace Devices::hid
