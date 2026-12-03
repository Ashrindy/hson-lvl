#pragma once
#include "../io/idirectory.h"
#include "../io/ifile.h"

class IncludeManager {
public:
    std::vector<std::unique_ptr<IDirectory>> includeDirectories{};

    void registerDirectory(const std::filesystem::path& directory);
    std::unique_ptr<IFile> getFile(const std::string& filename) const;
    bool existsFile(const std::string& filename) const;
    std::filesystem::path getFilepath(const std::string& filename) const;
};
