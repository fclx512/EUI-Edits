#pragma once

#include <string>

namespace neo::platform {

enum class DeleteStatus {
    Success,
    Cancelled,
    Error,
};

struct DeleteResult {
    DeleteStatus status = DeleteStatus::Error;
    std::string message;
};

// Performs the same containment checks without changing the filesystem.
DeleteResult validateVaultDeleteTarget(const std::string& vaultRoot,
                                       const std::string& relativePath);

// Deletes one vault entry. On Windows this asks the Shell to move it to the
// Recycle Bin; other platforms keep the existing permanent-delete behavior.
// `relativePath` must identify an entry below `vaultRoot`, never the root.
DeleteResult deleteVaultEntry(const std::string& vaultRoot,
                              const std::string& relativePath,
                              bool isDirectory);

// Opens the system file manager on one vault entry. Files open their parent
// folder with the entry selected; directories behave the same way (parent
// folder with the directory selected), matching the menu label "show in File
// Explorer". Performs the same containment checks as the delete path. Returns an
// empty message on success, otherwise a user-facing reason. Callers must not
// offer this entry on platforms where the implementation is unavailable.
DeleteResult revealVaultEntry(const std::string& vaultRoot,
                              const std::string& relativePath);

} // namespace neo::platform
