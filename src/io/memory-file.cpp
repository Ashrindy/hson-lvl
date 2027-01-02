#include "memory-file.h"
#include "idirectory.h"

void MemoryFile::read(void* dst, size_t size, size_t count, bool move) {
    size_t totalSize{ size * count };
    memcpy(dst, data.data() + currentPosition, totalSize);
    if (move)
        currentPosition += totalSize;
}

void MemoryFile::write(void* src, size_t size, size_t count, bool move) {
    size_t totalSize{ size * count };
    memcpy(data.data() + currentPosition, src, totalSize);
    if (move)
        currentPosition += totalSize;
}

void MemoryFile::clear() {
    data.clear();
    currentPosition = 0;
}

void MemoryFile::seek(size_t offset, SeekType type) {
    switch(type) {
    case SeekType::START: currentPosition = offset; break;
    case SeekType::CURRENT: currentPosition += offset; break;
    case SeekType::END: currentPosition = data.size() + offset; break;
    }
}

size_t MemoryFile::getCurrentPosition() {
    return currentPosition;
}

void MemoryFile::close() {

}

std::string MemoryFile::getName() {
    return "";
}

std::string MemoryFile::getExtension() {
    return "";
}

size_t MemoryFile::getFileSize() {
    return data.size();
}

std::vector<char> MemoryFile::getFileData() {
    return data;
}

std::unique_ptr<IDirectory> MemoryFile::getParent() {
    return {};
}

std::filesystem::path MemoryFile::getFullPath() {
    return "";
}

std::string MemoryFile::getFileExtension() {
    return "";
}

bool MemoryFile::isVirtual() {
    return true;
}

MemoryFile::~MemoryFile() {

}
