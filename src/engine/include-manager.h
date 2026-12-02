#pragma once
#include "../io/idirectory.h"

class IncludeManager {
public:
    std::vector<std::unique_ptr<IDirectory>> includeDirectories{};

    void registerDirectory(const std::filesystem::path& directory);
    std::filesystem::path getFilepath(const std::string& filename) const;
};
