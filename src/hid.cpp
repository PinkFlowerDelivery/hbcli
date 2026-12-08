#include "hid.hpp"

#include <hidapi.h>

#include <string>
#include <vector>

#include "devices_info.hpp"
#include "fmt/base.h"

namespace Devices::hid {

void HIDHandle::init(std::wstring serialNumber) {
    res = hid_init();

    hid_device_info* devInfo = hid_enumerate(0x0, 0x0);

    for (hid_device_info* dev = devInfo; dev != nullptr; dev = dev->next) {
        auto status = getDeviceStatus(dev->vendor_id, dev->product_id);

        if (status != Status::SUPPORTED) {
            continue;
        }

        if (!serialNumber.empty()) {
            if (!dev->serial_number || serialNumber != dev->serial_number) {
                continue;
            }
        }

        if (dev->interface_number !=
            getInterface(dev->vendor_id, dev->product_id)) {
            continue;
        }

        handle_ = hid_open_path(dev->path);
        hid_free_enumeration(devInfo);

        if (handle_ == nullptr) {
            fmt::println("Failed to open device");
        }
        return;
    }

    fmt::println("Device not found.");
    handle_ = nullptr;
}

bool HIDHandle::send(std::vector<uint8_t>& data) {
    if (data.empty()) {
        return false;
    }

    res = hid_write(handle_, data.data(), data.size());

    return res > 0;
};

std::vector<uint8_t> HIDHandle::read(int32_t timeoutMs) {
    std::vector<uint8_t> response(1024);
    res =
        hid_read_timeout(handle_, response.data(), response.size(), timeoutMs);

    if (res <= 0) {
        return {};
    }

    response.resize(res);

    return response;
};

std::wstring HIDHandle::getDeviceName() {
    std::wstring str(64, '\0');
    res = hid_get_product_string(handle_, str.data(), 64);

    if (res != 0) {
        return {};
    }

    return str;
};

HIDHandle::~HIDHandle() {
    hid_close(handle_);

    res = hid_exit();
};
}  // namespace Devices::hid
