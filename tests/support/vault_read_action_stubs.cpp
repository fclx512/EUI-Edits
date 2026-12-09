#include "platform/file_operations.h"

namespace neo::platform {

// Action fixtures replace Shell operations; an unexpected read action must not report success.
DeleteResult revealVaultEntry(const std::string&, const std::string&) {
    return {DeleteStatus::Error, "Reveal is unavailable in this test fixture"};
}

DeleteResult validateVaultDeleteTarget(const std::string&, const std::string&) {
    return {DeleteStatus::Error, "Path validation is unavailable in this test fixture"};
}

} // namespace neo::platform
