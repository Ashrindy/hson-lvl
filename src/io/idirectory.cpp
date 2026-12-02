#include "idirectory.h"
#include "directory.h"

std::unique_ptr<IDirectory> IDirectory::getDirectory(const std::filesystem::path& path) {
    if (path.extension() == ".pac") {
        return {};
    } 
    else {
        return std::move(std::make_unique<Directory>(path));
    }
}
