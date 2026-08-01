#include "EmbeddedDevice.h"
#include "AccessControlAPI.h"

#include <iostream>

EmbeddedDevice::EmbeddedDevice()
    : state_(DeviceState::Locked)
{
}

void EmbeddedDevice::requestOperation(int userId,
                                      std::string_view token)
{
    std::cout << "[Device] Processing User " << userId << '\n';

    const auto result = AccessControlAPI::verifyAccess(userId, token);

    if (result == AccessControlAPI::AccessResult::Granted)
    {
        state_ = DeviceState::Unlocked;
        std::cout << "Access Granted\n";
        executeHardwareAction();
    }
    else
    {
        state_ = DeviceState::AccessDenied;
        std::cout << "Access Denied\n";
    }
}

DeviceState EmbeddedDevice::getState() const
{
    return state_;
}

void EmbeddedDevice::executeHardwareAction()
{
    std::cout << "GPIO HIGH\n";
}