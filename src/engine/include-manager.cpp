#include "include-manager.h"

void IncludeManager::registerDirectory(const std::filesystem::path& directory) {
    for (auto& dir : includeDirectories) if (dir->getFullPath() == directory) return;
        
    includeDirectories.push_back(std::move(IDirectory::getDirectory(directory)));
}

std::filesystem::path IncludeManager::getFilepath(const std::string& filename) const {
    for (auto& dir : includeDirectories) {
        if (dir->containsFile(filename))
            return dir->getFullPath() / filename;
    }

    return {};
}
