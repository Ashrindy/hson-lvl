#include "lua-api.h"

DEFINE_CLASS_CONSTRUCTOR(Vector4) {
    int argc = lua_gettop(l);
    glm::vec4 value;

    // Vector4(float all)
    if (argc == 1) {
        if (lua_type(l, 1) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);

            value = glm::vec4{ (float)x };
        }
    }

    // Vector4(float x, float y, float z)
    if (argc == 3) {
        if (lua_type(l, 1) == LUA_TNUMBER && lua_type(l, 2) == LUA_TNUMBER && lua_type(l, 3) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);
            double y = luaL_checknumber(l, 2);
            double z = luaL_checknumber(l, 3);

            value = glm::vec4{ x, y, z, 1 };
        }
    }

    // Vector4(float x, float y, float z, float w)
    if (argc == 4) {
        if (lua_type(l, 1) == LUA_TNUMBER && lua_type(l, 2) == LUA_TNUMBER && lua_type(l, 3) == LUA_TNUMBER && lua_type(l, 4) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);
            double y = luaL_checknumber(l, 2);
            double z = luaL_checknumber(l, 3);
            double w = luaL_checknumber(l, 4);

            value = glm::vec4{ x, y, z, w };
        }
    }

    void* memory = lua_newuserdatauv(l, sizeof(glm::vec4), 0);

    new (memory) glm::vec4{ value };

    luaL_getmetatable(l, Vector4_METATABLE);
    lua_setmetatable(l, -2);

    return 1;
}
