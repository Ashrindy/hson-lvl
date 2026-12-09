#pragma once
#include "../io/ifile.h"
#include "../io/idirectory.h"
#include <hedgelib/sets/hl_hson.h>
#include <hedgelib/sets/hl_set_obj_type.h>
#include <lua.hpp>

class Template {
public:
    struct Config {
        std::filesystem::path gameFolder{ "E:\\Steam\\steamapps\\common\\SonicFrontiers\\image\\x64\\raw" };
    };

    std::unique_ptr<IDirectory> templateDirectory{};
    std::unordered_map<std::string, std::unique_ptr<IFile>> scriptFiles{};
    hl::set_object_type_database hsonTemplate{};
    Config config{};
    lua_State* luaState{ nullptr };

    void load(IDirectory* directory);
    bool loadScript(const std::string& name);
    std::vector<std::string> getDependencies(const std::string& objectType);
    std::string getModelName(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters);
    glm::mat4x4 getModelOffset(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters);
    inline bool containsObjectType(const std::string& objectType) {
        return scriptFiles.contains(objectType);
    }
    inline std::filesystem::path& getGameFolder() {
        return config.gameFolder;
    }

    inline ~Template() {
        lua_close(luaState);
    }
};

class TemplateManager {
public:
    std::vector<std::unique_ptr<Template>> templates{};
    Template* selectedTemplate{ nullptr };

    void loadTemplate(IDirectory* directory);
    inline void loadTemplate(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadTemplate(dir.get());
    }
    inline std::vector<std::string> getDependencies(const std::string& objectType) {
        if (selectedTemplate) return selectedTemplate->getDependencies(objectType);
        return {};
    }
    inline std::string getModelName(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters) {
        if (selectedTemplate) return selectedTemplate->getModelName(objectType, parameters);
        return "";
    }
    inline glm::mat4x4 getModelOffset(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters) {
        if (selectedTemplate) return selectedTemplate->getModelOffset(objectType, parameters);
        return { 1 };
    }
    inline bool containsObjectType(const std::string& objectType) {
        if (selectedTemplate) return selectedTemplate->containsObjectType(objectType);
        return false;
    }
    inline std::filesystem::path getGameFolder() {
        if (selectedTemplate) return selectedTemplate->getGameFolder();
        return {};
    }
};
