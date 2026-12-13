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
    
    PUSH_CLASS(Vector3, glm::vec3, value)
    return 1;
}
