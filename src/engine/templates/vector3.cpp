#include "lua-api.h"

DEFINE_CLASS_CONSTRUCTOR(Vector3) {
    int argc = lua_gettop(l);
    glm::vec3 value;

    // Vector3(float all)
    if (argc == 1) {
        if (lua_type(l, 1) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);

            value = glm::vec3{ (float)x };
        }
    }

    // Vector3(float x, float y, float z)
    if (argc == 3) {
        if (lua_type(l, 1) == LUA_TNUMBER && lua_type(l, 2) == LUA_TNUMBER && lua_type(l, 3) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);
            double y = luaL_checknumber(l, 2);
            double z = luaL_checknumber(l, 3);

            value = glm::vec3{ x, y, z };
        }
    }
    

    void* memory = lua_newuserdatauv(l, sizeof(glm::vec3), 0);

    new (memory) glm::vec3{ value };

    luaL_getmetatable(l, Vector3_METATABLE);
    lua_setmetatable(l, -2);

    return 1;
}
