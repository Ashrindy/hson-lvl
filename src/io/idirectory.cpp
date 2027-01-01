#include "idirectory.h"
#include "directory.h"
#include "pac-directory.h"
#include "../app.h"

#ifdef __linux__
std::unique_ptr<IDirectory> IDirectory::getDirectory(const std::filesystem::path& ogPath) {
    // Taken from `make_preferred`, but modified to replace backslashes with forward slashes.
    auto ogPathStr = ogPath.string();
    auto backslash = ogPathStr.find('\\');
    while (backslash != ogPathStr.npos) {
        ogPathStr[backslash] = '/';
        backslash = ogPathStr.find('\\', backslash);
    }
    std::filesystem::path path{ ogPathStr };
#else
std::unique_ptr<IDirectory> IDirectory::getDirectory(const std::filesystem::path& path) {
#endif
    std::filesystem::path pacPath = path.string() + std::string{ ".pac" };
    bool pacPathExists = std::filesystem::exists(pacPath);
    if (!std::filesystem::exists(path) && !pacPathExists)
        return nullptr;

    bool isPac = path.extension() == ".pac";
    if (isPac)
        pacPath = path;
    else
        isPac = pacPathExists;

    if (isPac) {
        auto& pacManager = Application::instance->pacManager;
        pacManager.registerPac(pacPath);
        return std::move(std::make_unique<PACDirectory>(pacPath, pacManager.pacs[pacPath]));
    } 
    else {
        return std::move(std::make_unique<Directory>(path));
    }
}
