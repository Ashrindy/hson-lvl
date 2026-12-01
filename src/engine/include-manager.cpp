#include "include-manager.h"

void IncludeManager::registerDirectory(const std::filesystem::path& directory) {
    if (std::find(includeDirectories.begin(), includeDirectories.end(), directory) != includeDirectories.end()) 
        return;
        
    includeDirectories.push_back(directory);
}

std::filesystem::path IncludeManager::getFilepath(const std::string& filename) const {
    for (auto& dir : includeDirectories) {
        auto filepath = dir / filename;
        if (std::filesystem::exists(filepath))
            return filepath;
    }

    return {};
}
