#include "lua-api.h"
#include "../../app.h"

DEFINE_CLASS_CONSTRUCTOR(Gismo) {
    int argc = lua_gettop(l);
    Gismo* value = (Gismo*)lua_newuserdatauv(l, sizeof(Gismo), 0); 
    new (value) Gismo{}; 

    // Gismo(string filename)
    if (argc >= 1) {
        if (lua_type(l, 1) == LUA_TSTRING) {
            const char* x = luaL_checkstring(l, 1);
            auto& includeManager = Application::instance->includeManager;
            auto path = std::string{ x } + ".gismod"; 
            if (includeManager.existsFile(path)) {
                auto file = includeManager.getFile(path);
                value->init(file.get());
            }
            else
                luaL_error(l, "Failed to initialize gismo, the inputted filename could not be found!");
        }
    }

    luaL_getmetatable(l, Gismo_METATABLE);
    lua_setmetatable(l, -2);
    return 1;
}

DEFINE_CLASS_DESTRUCTOR(Gismo) {
    auto* gismo = CHECK_CLASS(Gismo, Gismo, 1);
    gismo->fileData.clear();
    return 0;
}

DEFINE_CLASS_FUNCTION(Gismo, GetModelName) {
    auto& gismo = *CHECK_CLASS(Gismo, Gismo, 1);

    lua_pushstring(l, gismo.getModelName());

    return 1;
}
