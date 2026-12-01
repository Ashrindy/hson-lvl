#pragma once

class IncludeManager {
public:
    std::vector<std::filesystem::path> includeDirectories{};

    void registerDirectory(const std::filesystem::path& directory);
    std::filesystem::path getFilepath(const std::string& filename) const;
};
