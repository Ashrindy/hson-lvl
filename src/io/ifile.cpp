#include "ifile.h"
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
    if (!std::filesystem::exists(path))
        return nullptr;

    if (path.parent_path().extension() == ".pac") {
        return nullptr;
    }
    else {
        return std::move(std::make_unique<File>(path, "r+"));
    }
}
