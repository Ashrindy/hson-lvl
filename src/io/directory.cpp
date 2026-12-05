#include "directory.h"
#include "file.h"

std::vector<std::unique_ptr<IFile>> Directory::getFiles() {
    std::vector<std::unique_ptr<IFile>> files{};
    for (auto file : std::filesystem::directory_iterator{ path }) {
        if (!file.is_regular_file()) continue;
        if (file.path().extension() == ".pac") continue;

        files.emplace_back(std::move(std::make_unique<File>(file.path(), "rb")));
    }
    return files;
}

std::unique_ptr<IFile> Directory::getFile(const std::string& name) {
    if (containsFile(name))
        return std::move(std::make_unique<File>(path / name, "rb"));

    return {};
}

bool Directory::containsFile(const std::string& name) {
    return std::filesystem::exists(path / name);
}

std::unique_ptr<IFile> Directory::getFileByExtension(const std::string& extension) {
    for (auto file : std::filesystem::directory_iterator{ path }) {
        if (!file.is_regular_file()) continue;
        if (file.path().extension() == ".pac") continue;
        if (file.path().extension() != extension) continue;

        return std::move(std::make_unique<File>(file.path(), "rb"));
    }
    return {};
}

std::vector<std::unique_ptr<IFile>> Directory::getFilesByExtension(const std::string& extension) {
    std::vector<std::unique_ptr<IFile>> files{};
    for (auto file : std::filesystem::directory_iterator{ path }) {
        if (!file.is_regular_file()) continue;
        if (file.path().extension() == ".pac") continue;
        if (file.path().extension() != extension) continue;

        files.emplace_back(std::move(std::make_unique<File>(file.path(), "rb")));
    }
    return files;
}

std::vector<std::unique_ptr<IDirectory>> Directory::getDirectories() {
    std::vector<std::unique_ptr<IDirectory>> dirs{};
    for (auto dir : std::filesystem::directory_iterator{ path }) {
        if (dir.is_directory()) {
            dirs.emplace_back(std::move(std::make_unique<Directory>(dir.path())));
        }
        else if (dir.is_regular_file() && dir.path().extension() == ".pac") {

        }
    }
    return dirs;
}

std::filesystem::path Directory::getFullPath() {
    return path;
}

std::string Directory::getName() {
    return path.stem().string();
}
