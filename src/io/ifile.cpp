#include "ifile.h"
#include "file.h"

std::unique_ptr<IFile> IFile::getFile(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path))
        return nullptr;

    if (path.parent_path().extension() == ".pac") {
        return nullptr;
    }
    else {
        return std::move(std::make_unique<File>(path, "rb"));
    }
}
