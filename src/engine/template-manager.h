#pragma once
#include "../io/ifile.h"
#include "../io/idirectory.h"
#include <hedgelib/sets/hl_hson.h>
#include <hedgelib/sets/hl_set_obj_type.h>
#ifdef WIN32
#include <lua.hpp>
#else
#include <lua5.4/lua.hpp>
#include <lua5.4/lauxlib.h>
#endif

class Object;

class Template {
public:
    struct Config {
        struct Stage {
            std::string displayName{};
            std::string name{};
            std::string setdataDirName{};
            std::string terrainDirName{};
            std::vector<std::string> attributes{};
        };

        std::filesystem::path gameFolder{};
        std::optional<std::string> ntspFolder{};
        std::string terrainType{};
        std::string startCameraObjectType{};
        std::vector<Stage> stages{};
    };

    std::unique_ptr<IDirectory> templateDirectory{};
    std::unordered_map<std::string, std::unique_ptr<IFile>> scriptFiles{};
    hl::set_object_type_database hsonTemplate{};
    Config config{};
    lua_State* luaState{ nullptr };

    void load(IDirectory* directory);
    bool loadScript(const std::string& name);
    std::vector<std::string> getDependencies(const std::string& objectType);
    void initializeObject(const std::string& objectType, Object* object);
    void parameterUpdateCallback(const std::string& objectType, Object* object);
    inline bool containsObjectType(const std::string& objectType) {
        return scriptFiles.contains(objectType);
    }
    inline std::filesystem::path& getGameFolder() {
        return config.gameFolder;
    }
    inline std::string& getTerrainType() {
        return config.terrainType;
    }

    inline ~Template() {
        lua_close(luaState);
    }
};

class TemplateManager {
public:
    std::unordered_map<std::string, Template::Config> templateConfigs{};
    std::unordered_map<std::string, std::unique_ptr<Template>> templates{};
    Template* selectedTemplate{ nullptr };

    void init();
    void setTemplate(Template* temp);
    inline void setTemplate(const std::string& name) {
        if (templates.contains(name))
            setTemplate(templates[name].get());
    }
    void loadSettings();
    void loadConfigs();
    void loadTemplate(IDirectory* directory);
    inline void loadTemplate(const std::filesystem::path& path) {
        auto dir = IDirectory::getDirectory(path);
        loadTemplate(dir.get());
    }
    inline std::vector<std::string> getDependencies(const std::string& objectType) {
        if (selectedTemplate) return selectedTemplate->getDependencies(objectType);
        return {};
    }
    inline void initializeObject(const std::string& objectType, Object* object) {
        if (selectedTemplate) selectedTemplate->initializeObject(objectType, object);
    }
    inline bool containsObjectType(const std::string& objectType) {
        if (selectedTemplate) return selectedTemplate->containsObjectType(objectType);
        return false;
    }
    inline std::filesystem::path getGameFolder() {
        if (selectedTemplate) return selectedTemplate->getGameFolder();
        return {};
    }
    inline std::string getTerrainType() {
        if (selectedTemplate) return selectedTemplate->getTerrainType();
        return {};
    }
};
