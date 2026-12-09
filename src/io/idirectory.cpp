#include "idirectory.h"
#include "directory.h"
#include "pac-directory.h"
#include "../app.h"

std::unique_ptr<IDirectory> IDirectory::getDirectory(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path))
        return nullptr;

    if (path.extension() == ".pac") {
        auto& pacManager = Application::instance->pacManager;
        pacManager.registerPac(path);
        return std::move(std::make_unique<PACDirectory>(path, pacManager.pacs[path]));
    } 
    else {
        return std::move(std::make_unique<Directory>(path));
    }
}
