#pragma once

class IFile;

class IDirectory {
public:
    virtual std::vector<std::unique_ptr<IFile>> getFiles() = 0;
    virtual std::unique_ptr<IFile> getFile(const std::string& name) = 0;
    virtual bool containsFile(const std::string& name) = 0;
    virtual bool containsDirectory(const std::string& name) = 0;
    virtual std::unique_ptr<IFile> getFileByExtension(const std::string& extension) = 0;
    virtual std::vector<std::unique_ptr<IFile>> getFilesByExtension(const std::string& extension) = 0;
    virtual std::vector<std::unique_ptr<IDirectory>> getDirectories() = 0;
    virtual std::unique_ptr<IDirectory> getDirectoryByName(const std::string& name) = 0;
    virtual std::filesystem::path getFullPath() = 0;
    virtual std::string getName() = 0;
    virtual std::string getStem() = 0;
    virtual void saveDirectory() = 0;
    virtual ~IDirectory() = default;

    static std::unique_ptr<IDirectory> getDirectory(const std::filesystem::path& path);
};
