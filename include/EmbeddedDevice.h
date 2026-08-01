#pragma once

#include "DeviceState.h"

#include <string_view>

class EmbeddedDevice
{
public:

    EmbeddedDevice();

    // Request operation with 
    // @User Id - user id provided
    // @Token - token provided
    void requestOperation(int userId, std::string_view token);

    DeviceState getState() const;

private:

    DeviceState state_;

    // Execute Hardware action for user
    void executeHardwareAction();
    
};