#pragma once

#include <string>
#include <string_view>

struct UserAccess
{
    int userId;
    std::string authToken;
    bool hasPermission;
};
