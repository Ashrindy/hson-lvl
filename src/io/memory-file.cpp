#include "memory-file.h"

void MemoryFile::read(void* dst, size_t size, size_t count, bool move) {

}

void MemoryFile::seek(size_t offset, SeekType type) {
    switch(type) {
    case SeekType::START: currentPosition = offset; break;
    case SeekType::CURRENT: currentPosition += offset; break;
    case SeekType::END: currentPosition = dataSize + offset; break;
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
    return dataSize;
}

std::vector<char> MemoryFile::getFileData() {
    return {};
}

MemoryFile::~MemoryFile() {

}
