#pragma once

#include <string_view>

class IUserAccessRepository;

class AccessControlAPI
{
public:
    enum class AccessResult
    {
        Granted,
        Denied,
        UnknownUser
    };

    // Verify access based on the supplied user id and token.
    static AccessResult verifyAccess(int userId, std::string_view token);
    static AccessResult verifyAccess(int userId,
                                     std::string_view token,
                                     const IUserAccessRepository& repository);
};