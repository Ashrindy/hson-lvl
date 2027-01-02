#include "pac-directory.h"
#include "pac-file.h"
#include "../app.h"
#include <algorithm>
#include <hedgelib/archives/hl_pacx.h>

#define DEPEND_FILENAME "!DEPENDENCIES.txt"

void PACDirectory::loadDependencies() {
    if (containsFile(DEPEND_FILENAME)) {
        auto dependFile = getFile(DEPEND_FILENAME);
        auto fileData = dependFile->getFileData();
        std::string_view data{ fileData.data(), fileData.size() };
        std::istringstream stream{ std::string{ data } };

        auto* app = Application::instance;
        auto& includeManager = app->includeManager;
        const std::filesystem::path gameFolder{ app->templateManager.selectedTemplate->getGameFolder() };
        std::string line;
        while (std::getline(stream, line)) 
            includeManager.registerDirectory(gameFolder / (line + ".pac"));
    }
}

std::vector<std::unique_ptr<IFile>> PACDirectory::getFiles() {
    std::vector<std::unique_ptr<IFile>> files{};

    for (auto& x : pac.archive)
        files.emplace_back(std::move(std::make_unique<PACFile>(path / x.name(), x)));

    return files;
}

std::unique_ptr<IFile> PACDirectory::getFile(const std::string& name) {
#ifdef HL_IN_WIN32_UNICODE
    std::wstring convName{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(name) };
    for (auto& x : pac.archive) {
        if (x.name() == convName)
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }
#else
    for (auto& x : pac.archive) {
        if (x.name() == name)
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }
#endif

    return {};
}

bool PACDirectory::containsFile(const std::string& name) {
#ifdef HL_IN_WIN32_UNICODE
    std::wstring convName{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(name) };

    return std::any_of(pac.archive.begin(), pac.archive.end(), [&convName](const auto& x) {
        return x.name() == convName;
    });
#else
    return std::any_of(pac.archive.begin(), pac.archive.end(), [&name](const auto& x) {
        return x.name() == name;
    });
#endif
}

bool PACDirectory::containsDirectory(const std::string& name) {
    return false;
}

std::unique_ptr<IFile> PACDirectory::getFileByExtension(const std::string& extension) {
#ifdef HL_IN_WIN32_UNICODE
    std::wstring convExt{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(extension) };
    for (auto& x : pac.archive) {
        std::wstring filename{ x.name() };
        if (filename.ends_with(convExt))
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }
#else
    for (auto& x : pac.archive) {
        std::string filename{ x.name() };
        if (filename.ends_with(extension))
            return std::move(std::make_unique<PACFile>(path / x.name(), x));
    }
#endif

    return {};
}

std::vector<std::unique_ptr<IFile>> PACDirectory::getFilesByExtension(const std::string& extension) {
    std::vector<std::unique_ptr<IFile>> files{};

#ifdef HL_IN_WIN32_UNICODE
    std::wstring convExt{ std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(extension) };
    for (auto& x : pac.archive) {
        std::wstring filename{ x.name() };
        if (filename.ends_with(convExt))
            files.emplace_back(std::move(std::make_unique<PACFile>(path / x.name(), x)));
    }
#else
    for (auto& x : pac.archive) {
        std::string filename{ x.name() };
        if (filename.ends_with(extension))
            files.emplace_back(std::move(std::make_unique<PACFile>(path / x.name(), x)));
    }
#endif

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

std::string PACDirectory::getStem() {
    return path.stem().string();
}

void PACDirectory::saveDirectory() {
    switch (pac.version) {
        case PACManager::PAC::Version::V403: {
            hl::pacx::v4::v03::save(pac.archive, 
                hl::pacx::v4::default_lz4_max_chunk_size,
                hl::compress_type::lz4,
                hl::bina::endian_flag::little,
                hl::pacx::rangers_ext_count,
                hl::pacx::rangers_exts,
                path.string().c_str());
            break;
        }
        case PACManager::PAC::Version::V405: {
            hl::pacx::v4::v05::save(pac.archive, 
                hl::pacx::v4::default_lz4_max_chunk_size,
                hl::compress_type::lz4,
                hl::bina::endian_flag::little,
                hl::pacx::miller_ext_count,
                hl::pacx::miller_exts,
                path.string().c_str());
            break;
        }
    }
}
