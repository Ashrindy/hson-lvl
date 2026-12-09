#include "pac-directory.h"
#include "pac-file.h"
#include <algorithm>

std::vector<std::unique_ptr<IFile>> PACDirectory::getFiles() {
    std::vector<std::unique_ptr<IFile>> files{};

    for (auto& x : pac.archive)
        files.emplace_back(std::move(std::make_unique<PACFile>(path / x.name(), x)));

    return files;
}

std::unique_ptr<IFile> PACDirectory::getFile(const std::string& name) {
    std::wstring convName{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(name) };
    for (auto& x : pac.archive) {
        if (x.name() == convName)
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }

    return {};
}

bool PACDirectory::containsFile(const std::string& name) {
    std::wstring convName{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(name) };

    return std::any_of(pac.archive.begin(), pac.archive.end(), [&convName](const auto& x) {
        return x.name() == convName;
    });
}

bool PACDirectory::containsDirectory(const std::string& name) {
    return false;
}

std::unique_ptr<IFile> PACDirectory::getFileByExtension(const std::string& extension) {
    std::wstring convExt{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(extension) };
    for (auto& x : pac.archive) {
        std::wstring filename{ x.name() };
        if (filename.ends_with(convExt))
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }

    return {};
}

std::vector<std::unique_ptr<IFile>> PACDirectory::getFilesByExtension(const std::string& extension) {
    std::vector<std::unique_ptr<IFile>> files{};

    std::wstring convExt{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(extension) };
    for (auto& x : pac.archive) {
        std::wstring filename{ x.name() };
        if (filename.ends_with(convExt))
            files.emplace_back(std::move(std::make_unique<PACFile>(path / x.name(), x)));
    }

    return files;
}

std::vector<std::unique_ptr<IDirectory>> PACDirectory::getDirectories() {
    return {};
}

std::unique_ptr<IDirectory> PACDirectory::getDirectoryByName(const std::string& name) {
    return {};
}

std::filesystem::path PACDirectory::getFullPath() {
    return path;
}

std::string PACDirectory::getName() {
    return path.filename().string();
}
