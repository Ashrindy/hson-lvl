#include "ifile.h"
#include "idirectory.h"
#include "file.h"

#ifdef __linux__
std::unique_ptr<IFile> IFile::getFile(const std::filesystem::path& ogPath) {
    // Taken from `make_preferred`, but modified to replace backslashes with forward slashes.
    auto ogPathStr = ogPath.string();
    auto backslash = ogPathStr.find('\\');
    while (backslash != ogPathStr.npos) {
        ogPathStr[backslash] = '/';
        backslash = ogPathStr.find('\\', backslash);
    }
    std::filesystem::path path{ ogPathStr };
#else
std::unique_ptr<IFile> IFile::getFile(const std::filesystem::path& path) {
#endif
    auto parentPath = path.parent_path();
    bool pacExists = parentPath.extension() == ".pac" && std::filesystem::exists(parentPath);
    if (!std::filesystem::exists(path) && !pacExists)
        return nullptr;

    if (pacExists) {
        auto pacDirectory = IDirectory::getDirectory(parentPath);
        return pacDirectory->getFile(path.filename());
    }
    else {
        return std::move(std::make_unique<File>(path, "r+"));
    }
}
