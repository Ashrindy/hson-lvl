#pragma once
#include "ifile.h"
#include <hedgelib/archives/hl_archive.h>

class PACFile : public IFile {
    std::filesystem::path path{};
    hl::archive_entry& archiveEntry;
    size_t currentPosition{ 0 };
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

    inline PACFile(const std::filesystem::path& path, hl::archive_entry& archiveEntry) : path{ path }, archiveEntry{ archiveEntry } {}
};
