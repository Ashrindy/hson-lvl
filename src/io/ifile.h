#pragma once

class IDirectory;

class IFile {
public:
    enum class SeekType {
        START,
        CURRENT,
        END
    };

    virtual void read(void* dst, size_t size, size_t count = 1, bool move = true) = 0;
    virtual void write(void* src, size_t size, size_t count = 1, bool move = true) = 0;
    virtual void clear() = 0;
    virtual void seek(size_t offset, SeekType type) = 0;
    inline void skip(size_t offset) { seek(offset, SeekType::CURRENT); }
    virtual size_t getCurrentPosition() = 0;
    virtual void close() = 0;
    virtual std::string getName() = 0;
    virtual std::string getExtension() = 0;
    virtual size_t getFileSize() = 0;
    virtual std::vector<char> getFileData() = 0;
    virtual std::unique_ptr<IDirectory> getParent() = 0;
    virtual std::filesystem::path getFullPath() = 0;
    virtual std::string getFileExtension() = 0;
    virtual bool isVirtual() = 0;
    virtual ~IFile() = default;

    static std::unique_ptr<IFile> getFile(const std::filesystem::path& path);
};
