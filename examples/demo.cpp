#include "EmbeddedDevice.h"

int main()
{
    EmbeddedDevice device;

    device.requestOperation(101,
                            "TOKEN_ADMIN_123");

    device.requestOperation(104,
                            "BAD_TOKEN");

    device.requestOperation(102,
                            "TOKEN_GUEST_456");

    return 0;
}