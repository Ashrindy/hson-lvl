#include "file.h"
#include "directory.h"

void File::read(void* dst, size_t size, size_t count, bool move) {
    fread(dst, size, count, file);
    if (!move) fseek(file, -(size * count), SEEK_CUR);
}

void File::write(void* src, size_t size, size_t count, bool move) {
    fwrite(src, size, count, file);
    if (!move) fseek(file, -(size * count), SEEK_CUR);
}

void File::clear() {
    ftruncate(fileno(file), 0);
    fseek(file, 0, SEEK_SET);
}

void File::seek(size_t offset, SeekType type) {
    fseek(file, offset, (int)type);
}

size_t File::getCurrentPosition() {
    return ftell(file);
}

void File::close() {
    fclose(file);
    file = nullptr;
}

std::string File::getName() {
    return filepath.stem().string();
}

std::string File::getExtension() {
    return filepath.extension().string();
}

size_t File::getFileSize() {
    if (fileSize == 0) {
        size_t prevPos = ftell(file);
        fseek(file, 0, SEEK_END);
        fileSize = ftell(file);
        fseek(file, prevPos, SEEK_SET);
    }

    return fileSize;
}

std::vector<char> File::getFileData() {
    std::vector<char> data{};
    data.resize(getFileSize());
    read(data.data(), data.size(), 1, false);
    return data;
}

std::unique_ptr<IDirectory> File::getParent() {
    return std::make_unique<Directory>(filepath.parent_path());
}

File::File(const std::filesystem::path& filepath, const char* mode) : filepath{ filepath } {
    file = fopen(filepath.string().c_str(), mode);
}

std::filesystem::path File::getFullPath() {
    return filepath;
}

std::string File::getFileExtension() {
    return filepath.extension();
}

bool File::isVirtual() {
    return false;
}

File::~File() {
    close();
}
