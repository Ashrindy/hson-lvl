#include "idirectory.h"
#include "directory.h"
#include "pac-directory.h"
#include "../app.h"

std::unique_ptr<IDirectory> IDirectory::getDirectory(const std::filesystem::path& path) {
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
