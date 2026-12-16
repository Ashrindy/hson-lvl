#include "include-manager.h"
#include <algorithm>

void IncludeManager::registerDirectory(const std::filesystem::path& directory) {
    for (auto& dir : includeDirectories) if (dir->getFullPath() == directory) return;
        
    auto newDir = IDirectory::getDirectory(directory);
    if (!newDir) {
        WARNING_LOG("(IncludeManager) Failed to register include '%s'", directory.string().c_str());
        return;
    }
    includeDirectories.push_back(std::move(newDir));
    INFO_LOG("(IncludeManager) Successfully registered include '%s'", directory.string().c_str());
}

std::unique_ptr<IFile> IncludeManager::getFile(const std::string& filename) const {
    if (filename == "") return {};

    for (auto& dir : includeDirectories) {
        if (dir->containsFile(filename))
            return dir->getFile(filename);
    }

    return {};
}

bool IncludeManager::existsFile(const std::string& filename) const {
    return std::any_of(includeDirectories.begin(), includeDirectories.end(), [&filename](const auto& x) {
        return x->containsFile(filename);
    });
}

std::filesystem::path IncludeManager::getFilepath(const std::string& filename) const {
    for (auto& dir : includeDirectories) {
        if (dir->containsFile(filename))
            return dir->getFullPath() / filename;
    }

    return {};
}
