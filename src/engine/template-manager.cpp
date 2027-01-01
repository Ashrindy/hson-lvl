#include "template-manager.h"
#include "object-manager.h"
#include "../log.h"
#include "templates/lua-api.h"
#include <yyjson.h>

void Template::load(IDirectory* directory) {
    templateDirectory = IDirectory::getDirectory(directory->getFullPath());
    if (templateDirectory->containsDirectory("scripts")) {
        auto luaFiles = templateDirectory->getDirectoryByName("scripts")->getFilesByExtension(".lua");
        for (auto& luaFile : luaFiles)
            scriptFiles[luaFile->getName()] = std::move(luaFile);
    }

    if (templateDirectory->containsFile("hson_template.json")) {
        auto templateFileData = templateDirectory->getFile("hson_template.json")->getFileData();
        hsonTemplate.parse(templateFileData.data(), templateFileData.size());
    }

    luaState = luaL_newstate();
    luaL_openlibs(luaState);
    registerAPI(luaState);
}

bool Template::loadScript(const std::string& objectType) {
    if (!scriptFiles.contains(objectType)) return false;

    auto& scriptFile = scriptFiles[objectType];
    if (scriptFile->isVirtual()) {
        auto fileData = scriptFile->getFileData();
        if (luaL_dostring(luaState, fileData.data()) != LUA_OK) {
            ERROR_LOG("(Template) Failed to load '%s.lua': %s", scriptFile->getName().c_str(), lua_tostring(luaState, -1));
            lua_pop(luaState, 1);
            return false;
        }
    }
    else {
        if (luaL_dofile(luaState, scriptFile->getFullPath().string().c_str()) != LUA_OK) {
            ERROR_LOG("(Template) Failed to load '%s.lua': %s", scriptFile->getName().c_str(), lua_tostring(luaState, -1));
            lua_pop(luaState, 1);
            return false;
        }
    }

    // Force new module directory for `require`
    lua_getglobal(luaState, "package");
    lua_getfield(luaState, -1, "path");

    const char* oldPath = lua_tostring(luaState, -1);

    std::string newPath = std::string{ oldPath } + ";" + (scriptFile->getParent()->getFullPath() / "?.lua").string();

    lua_pop(luaState, 1);

    lua_pushstring(luaState, newPath.c_str());
    lua_setfield(luaState, -2, "path");

    lua_pop(luaState, 1);

    return true;
}

std::vector<std::string> Template::getDependencies(const std::string& objectType) {
    auto* l = luaState;
    lua_pushnil(l);
    lua_setglobal(l, "getDependencies");

    if (!loadScript(objectType)) return {};

    auto type = lua_getglobal(l, "getDependencies");

    if (type != LUA_TFUNCTION) {
        lua_pop(l, 1);
        return {};
    }

    if (lua_pcall(l, 0, LUA_MULTRET, 0) != LUA_OK) {
        ERROR_LOG("(Template) Failed to execute 'getDependencies' - '%s.lua': %s", objectType.c_str(), lua_tostring(l, -1));
        lua_pop(l, 1);
        return {};
    }

    int dependencyCount = lua_gettop(l);

    std::vector<std::string> dependencies{};
    for (int i = 1; i <= dependencyCount; ++i) {
        if (lua_isstring(l, i)) {
            size_t length = 0;
            const char* result = lua_tolstring(l, -1, &length);
            dependencies.emplace_back(result, length);
        }
    }

    return dependencies;
}

void Template::initializeObject(const std::string& objectType, Object* object) {
    auto* l = luaState;
    lua_pushnil(l);
    lua_setglobal(l, "initializeObject");

    if (!loadScript(objectType)) return;

    auto type = lua_getglobal(l, "initializeObject");

    if (type != LUA_TFUNCTION) {
        lua_pop(l, 1);
        return;
    }

    PUSH_CLASS(Object, Object*, object);

    if (lua_pcall(l, 1, 0, 0) != LUA_OK) {
        ERROR_LOG("(Template) Failed to execute 'initializeObject' - '%s.lua': %s", objectType.c_str(), lua_tostring(l, -1));
        lua_pop(l, 1);
        return;
    }
}

void Template::parameterUpdateCallback(const std::string& objectType, Object* object) {
    auto* l = luaState;
    lua_pushnil(l);
    lua_setglobal(l, "onParameterUpdate");

    if (!loadScript(objectType)) return;

    auto type = lua_getglobal(l, "onParameterUpdate");

    if (type != LUA_TFUNCTION) {
        lua_pop(l, 1);
        return;
    }

    PUSH_CLASS(Object, Object*, object);

    if (lua_pcall(l, 1, 0, 0) != LUA_OK) {
        ERROR_LOG("(Template) Failed to execute 'onParameterUpdate' - '%s.lua': %s", objectType.c_str(), lua_tostring(l, -1));
        lua_pop(l, 1);
        return;
    }
}

void TemplateManager::init() {
    loadSettings();
    loadConfigs();
    auto templateDir = IDirectory::getDirectory("templates");
    auto childDirectories = templateDir->getDirectories();
    for (const auto& dir : childDirectories)
        loadTemplate(dir.get());
}

void TemplateManager::setTemplate(Template* temp) {
    selectedTemplate = temp;
}

void TemplateManager::loadSettings() {
    const std::filesystem::path path = "template-settings.json";

    if (!std::filesystem::exists(path)) return;

    yyjson_read_err error{};
    yyjson_doc* doc = yyjson_read_file(path.string().c_str(), YYJSON_READ_NOFLAG, nullptr, &error);
    yyjson_val* root = yyjson_doc_get_root(doc);

    yyjson_val* configs = yyjson_obj_get(root, "configs");
    size_t idx, max;
    yyjson_val* key;
    yyjson_val* value;

    yyjson_obj_foreach(configs, idx, max, key, value) {
        auto& config = templateConfigs[yyjson_get_str(key)];
        yyjson_val* pathValue = yyjson_obj_get(value, "path");
        config.gameFolder = yyjson_get_str(pathValue);
    }

    yyjson_doc_free(doc);
}

void TemplateManager::loadConfigs() {
    for (auto& [name, config] : templateConfigs) {
        const std::filesystem::path path = std::filesystem::path{ "templates" } / name / "config.json";

        yyjson_read_err error{};
        yyjson_doc* doc = yyjson_read_file(path.string().c_str(), YYJSON_READ_NOFLAG, nullptr, &error);
        yyjson_val* root = yyjson_doc_get_root(doc);

        if (auto* jsonValue = yyjson_obj_get(root, "terrainType"))
            config.terrainType = yyjson_get_str(jsonValue);

        if (auto* jsonValue = yyjson_obj_get(root, "ntspFolder"))
            config.ntspFolder = yyjson_get_str(jsonValue);

        if (auto* jsonValue = yyjson_obj_get(root, "startCameraObjectType"))
            config.startCameraObjectType = yyjson_get_str(jsonValue);

        if (auto* stagesValue = yyjson_obj_get(root, "stages")) {
            size_t stageIdx, stageMax;
            yyjson_val* stageValue;
            yyjson_arr_foreach(stagesValue, stageIdx, stageMax, stageValue) {
                auto& stage = config.stages.emplace_back();
                stage.displayName = yyjson_get_str(yyjson_obj_get(stageValue, "displayName"));
                stage.name = yyjson_get_str(yyjson_obj_get(stageValue, "name"));
                stage.setdataDirName = yyjson_get_str(yyjson_obj_get(stageValue, "setdataDirName"));
                stage.terrainDirName = yyjson_get_str(yyjson_obj_get(stageValue, "terrainDirName"));
                if (auto* attributesValue = yyjson_obj_get(stageValue, "attributes")) {
                    size_t attributeIdx, attributeMax;
                    yyjson_val* attributeValue;
                    yyjson_arr_foreach(attributesValue, attributeIdx, attributeMax, attributeValue) {
                        stage.attributes.emplace_back() = yyjson_get_str(attributeValue);
                    }
                }
            }
        }

        yyjson_doc_free(doc);
    }
}

void TemplateManager::loadTemplate(IDirectory* directory) {
    auto name = directory->getName();
    auto& newTemplate = templates[name];
    newTemplate = std::move(std::make_unique<Template>());
    newTemplate->load(directory);

    if (templateConfigs.contains(name))
        newTemplate->config = templateConfigs[name];

    if (!selectedTemplate)
        selectedTemplate = newTemplate.get();

    INFO_LOG("(TemplateManager) Successfully loaded template '%s'", directory->getName().c_str());
}
