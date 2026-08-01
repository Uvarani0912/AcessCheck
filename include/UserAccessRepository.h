#pragma once

#include "UserAccess.h"

#include <optional>

class IUserAccessRepository
{
public:
    virtual ~IUserAccessRepository() = default;
    virtual std::optional<UserAccess> findUser(int userId) const = 0;
};
