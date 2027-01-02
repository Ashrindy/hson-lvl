#pragma once
#include <hedgelib/archives/hl_archive.h>

class PACManager {
public:
    struct PAC {
        enum class Version {
            V403,
            V405
        };

        hl::archive archive{};
        Version version{};
    };

    std::unordered_map<std::filesystem::path, PAC> pacs{};

    void registerPac(const std::filesystem::path& path);
};
