#include "directory.h"
#include "pac-directory.h"
#include "file.h"
#include "../app.h"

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

bool Directory::containsDirectory(const std::string& name) {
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
    std::unordered_set<std::string> gottenDirs{};
    for (auto dir : std::filesystem::directory_iterator{ path }) {
        auto dirPath = dir.path();
        auto stem = dirPath.stem().string();
        if (gottenDirs.contains(stem)) continue;
        gottenDirs.insert(stem);
        if (dir.is_directory())
            dirs.emplace_back(std::move(std::make_unique<Directory>(dirPath)));
        else if (dir.is_regular_file() && dirPath.extension() == ".pac") {
            auto& pacManager = Application::instance->pacManager;
            pacManager.registerPac(dirPath);
            dirs.emplace_back(std::move(std::make_unique<PACDirectory>(dirPath, pacManager.pacs[dirPath])));
        }
    }
    return dirs;
}

std::unique_ptr<IDirectory> Directory::getDirectoryByName(const std::string& name) {
    return IDirectory::getDirectory(path / name);
}

std::filesystem::path Directory::getFullPath() {
    return path;
}

std::string Directory::getName() {
    return path.stem().string();
}

std::string Directory::getStem() {
    return getName();
}

void Directory::saveDirectory() {}
