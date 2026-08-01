#include "AccessControlAPI.h"
#include "UserAccessRepository.h"

#include <cassert>
#include <optional>

class TestRepository : public IUserAccessRepository
{
public:
    std::optional<UserAccess> findUser(int userId) const override
    {
        if (userId == 200)
        {
            return UserAccess{200, "TOKEN_REMOTE_999", true};
        }

        return std::nullopt;
    }
};

int main()
{
    using AccessResult = AccessControlAPI::AccessResult;

    assert(AccessControlAPI::verifyAccess(101, "TOKEN_ADMIN_123") == AccessResult::Granted);
    assert(AccessControlAPI::verifyAccess(102, "TOKEN_GUEST_456") == AccessResult::Denied);
    assert(AccessControlAPI::verifyAccess(104, "TOKEN_ENGINEER_789") == AccessResult::Granted);
    assert(AccessControlAPI::verifyAccess(105, "TOKEN_VIEWER_321") == AccessResult::Denied);
    assert(AccessControlAPI::verifyAccess(999, "TOKEN_ADMIN_123") == AccessResult::UnknownUser);
    assert(AccessControlAPI::verifyAccess(109, "NOT_IN_DATABASE") == AccessResult::UnknownUser);
    assert(AccessControlAPI::verifyAccess(101, "BAD_TOKEN") == AccessResult::UnknownUser);

    TestRepository repository;
    assert(AccessControlAPI::verifyAccess(200, "TOKEN_REMOTE_999", repository) == AccessResult::Granted);
    assert(AccessControlAPI::verifyAccess(201, "TOKEN_REMOTE_999", repository) == AccessResult::UnknownUser);

    return 0;
}
