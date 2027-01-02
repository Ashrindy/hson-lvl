#pragma once
#include "idirectory.h"

class Directory : public IDirectory {
    std::filesystem::path path{};
public:
    virtual std::vector<std::unique_ptr<IFile>> getFiles() override;
    virtual std::unique_ptr<IFile> getFile(const std::string& name) override;
    virtual bool containsFile(const std::string& name) override;
    virtual bool containsDirectory(const std::string& name) override;
    virtual std::unique_ptr<IFile> getFileByExtension(const std::string& extension) override;
    virtual std::vector<std::unique_ptr<IFile>> getFilesByExtension(const std::string& extension) override;
    virtual std::vector<std::unique_ptr<IDirectory>> getDirectories() override;
    virtual std::unique_ptr<IDirectory> getDirectoryByName(const std::string& name) override;
    virtual std::filesystem::path getFullPath() override;
    virtual std::string getName() override;
    virtual std::string getStem() override;
    virtual void saveDirectory() override;

    inline Directory(const std::filesystem::path& path) : path{ path } {}
};
