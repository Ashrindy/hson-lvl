#include "template-manager.h"
#include "../log.h"
#include "templates/lua-api.h"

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

    return true;
}

std::vector<std::string> Template::getDependencies(const std::string& objectType) {
    if (!loadScript(objectType)) return {};
    auto* l = luaState;

    lua_getglobal(l, "getDependencies");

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

std::string Template::getModelName(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters) {
    if (!loadScript(objectType)) return "";
    auto* l = luaState;

    lua_getglobal(l, "getModelName");
    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &parameters);

    if (lua_pcall(l, 1, 1, 0) != LUA_OK) {
        ERROR_LOG("(Template) Failed to execute 'getModelName' - '%s.lua': %s", objectType.c_str(), lua_tostring(l, -1));
        lua_pop(l, 1);
        return "";
    }

    size_t length = 0;
    const char* result = lua_tolstring(l, -1, &length);

    std::string modelPath = "";
    if (result)
        modelPath = { result, length };

    lua_pop(l, 1);

    return modelPath;
}

glm::mat4x4 Template::getModelOffset(const std::string& objectType, hl::radix_tree<hl::hson::parameter>& parameters) {
    if (!loadScript(objectType)) return { 1 };
    auto* l = luaState;

    lua_getglobal(l, "getModelOffset");
    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &parameters);

    if (lua_pcall(l, 1, 1, 0) != LUA_OK) {
        ERROR_LOG("(Template) Failed to execute 'getModelOffset' - '%s.lua': %s", objectType.c_str(), lua_tostring(l, -1));
        lua_pop(l, 1);
        return { 1 };
    }

    glm::mat4x4& retValue = *CHECK_CLASS(glm::mat4x4, Matrix4x4, -1);

    lua_pop(l, 1);

    return retValue;
}

void TemplateManager::loadTemplate(IDirectory* directory) {
    auto& newTemplate = templates.emplace_back(std::move(std::make_unique<Template>()));
    newTemplate->load(directory);
    if (!selectedTemplate)
        selectedTemplate = newTemplate.get();

    INFO_LOG("(TemplateManager) Successfully loaded template '%s'", directory->getName().c_str());
}
