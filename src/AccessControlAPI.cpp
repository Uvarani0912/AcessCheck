#include "AccessControlAPI.h"
#include "UserAccess.h"
#include "UserAccessRepository.h"

#include <array>

namespace
{
const std::array<UserAccess, 8> kDefaultDatabase{{
    {101, "TOKEN_ADMIN_123", true},
    {102, "TOKEN_GUEST_456", false},
    {103, "TOKEN_EXPIRED", true},
    {104, "TOKEN_ENGINEER_789", true},
    {105, "TOKEN_VIEWER_321", false},
    {106, "TOKEN_MAINTENANCE_654", true},
    {107, "TOKEN_TESTER_147", false},
    {108, "TOKEN_OPERATOR_258", true},
}};

AccessControlAPI::AccessResult verifyAgainstDatabase(int userId,
                                                     std::string_view token,
                                                     const std::array<UserAccess, 8>& database)
{
    for (const auto& user : database)
    {
        if (user.userId == userId && user.authToken == token)
        {
            return user.hasPermission ? AccessControlAPI::AccessResult::Granted
                                     : AccessControlAPI::AccessResult::Denied;
        }
    }

    return AccessControlAPI::AccessResult::UnknownUser;
}
} // namespace

AccessControlAPI::AccessResult AccessControlAPI::verifyAccess(
    int userId,
    std::string_view token)
{
    return verifyAgainstDatabase(userId, token, kDefaultDatabase);
}

AccessControlAPI::AccessResult AccessControlAPI::verifyAccess(
    int userId,
    std::string_view token,
    const IUserAccessRepository& repository)
{
    const auto user = repository.findUser(userId);
    if (!user.has_value())
    {
        return AccessResult::UnknownUser;
    }

    if (user->authToken == token)
    {
        return user->hasPermission ? AccessResult::Granted
                                  : AccessResult::Denied;
    }

    return AccessResult::UnknownUser;
}