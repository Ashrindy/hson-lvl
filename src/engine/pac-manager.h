#pragma once
#include <hedgelib/archives/hl_archive.h>

class PACManager {
public:
    struct PAC {
        hl::archive archive{};
    };

    std::unordered_map<std::filesystem::path, PAC> pacs{};

    void registerPac(const std::filesystem::path& path);
};
