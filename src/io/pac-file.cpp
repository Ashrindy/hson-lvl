#include "pac-file.h"
#include "pac-directory.h"
#include "../app.h"

void PACFile::read(void* dst, size_t size, size_t count, bool move) {
    size_t totalSize{ size * count };
    memcpy(dst, (char*)archiveEntry.file_data() + currentPosition, totalSize);
    if (move)
        currentPosition += totalSize;
}

void PACFile::write(void* src, size_t size, size_t count, bool move) {
    size_t totalSize{ size * count };
    auto newPos{ currentPosition + totalSize };
    if (totalSize > archiveEntry.size() || newPos > archiveEntry.size()) {
        size_t newSize{ totalSize };
        if (newPos > totalSize) newSize = newPos;
        auto* newData = new char[newSize];
        if (archiveEntry.m_data) {
            memcpy(newData, archiveEntry.file_data(), archiveEntry.size());
            delete[] (char*)archiveEntry.m_data;
        }
        
        archiveEntry.m_data = newData;
        archiveEntry.m_size = newSize;
    }

    memcpy((char*)archiveEntry.file_data() + currentPosition, src, totalSize);
    if (move)
        currentPosition = newPos;
}

void PACFile::clear() {
    delete[] (char*)archiveEntry.m_data;
    archiveEntry.m_data = nullptr;
    archiveEntry.m_size = 0;
}

void PACFile::seek(size_t offset, SeekType type) {
    switch(type) {
    case SeekType::START: currentPosition = offset; break;
    case SeekType::CURRENT: currentPosition += offset; break;
    case SeekType::END: currentPosition = archiveEntry.size() + offset; break;
    }
}

size_t PACFile::getCurrentPosition() {
    return currentPosition;
}

void PACFile::close() {

}

std::string PACFile::getName() {
    return path.stem().string();
}

std::string PACFile::getExtension() {
    return path.extension().string();
}

size_t PACFile::getFileSize() {
    return archiveEntry.size();
}

std::vector<char> PACFile::getFileData() {
    std::vector<char> data{};
    data.resize(getFileSize());
    memcpy(data.data(), archiveEntry.file_data(), data.size());
    return data;
}

std::unique_ptr<IDirectory> PACFile::getParent() {
    auto pacPath = path.parent_path();
    return std::move(std::make_unique<PACDirectory>(pacPath, Application::instance->pacManager.pacs[pacPath]));
}

std::filesystem::path PACFile::getFullPath() {
    return path;
}

std::string PACFile::getFileExtension() {
    return path.extension();
}

bool PACFile::isVirtual() {
    return true;
}
