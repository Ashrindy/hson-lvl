#pragma once
#include "ifile.h"

class File : public IFile {
    FILE* file{ nullptr };
    size_t fileSize{ 0 };
    std::filesystem::path filepath{};
public:
    virtual void read(void* dst, size_t size, size_t count, bool move = true) override;
    virtual void write(void* src, size_t size, size_t count, bool move = true) override;
    virtual void clear() override;
    virtual void seek(size_t offset, SeekType type) override;
    virtual size_t getCurrentPosition() override;
    virtual void close() override;
    virtual std::string getName() override;
    virtual std::string getExtension() override;
    virtual size_t getFileSize() override;
    virtual std::vector<char> getFileData() override;
    virtual std::unique_ptr<IDirectory> getParent() override;
    virtual std::filesystem::path getFullPath() override;
    virtual std::string getFileExtension() override;
    virtual bool isVirtual() override;
    virtual ~File() override;

    File(const std::filesystem::path& filepath, const char* mode);
};
