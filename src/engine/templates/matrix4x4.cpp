#include "lua-api.h"

DEFINE_CLASS_CONSTRUCTOR(Matrix4x4) {
    int argc = lua_gettop(l);
    glm::mat4x4 value{ 1 };

    // Matrix4x4(float baseValue)
    if (argc == 1) {
        if (lua_type(l, 1) == LUA_TNUMBER) {
            double x = luaL_checknumber(l, 1);

            value = glm::mat4x4{ (float)x };
        }
    }

    // Matrix4x4(Vector3 pos, Vector3 rot, Vector3 scale)
    if (argc == 3) {
        if (luaL_testudata(l, 1, Vector3_METATABLE) && luaL_testudata(l, 2, Vector3_METATABLE) && luaL_testudata(l, 3, Vector3_METATABLE)) {
            auto& pos = *CHECK_CLASS(glm::vec3, Vector3, 1);
            auto& rot = *CHECK_CLASS(glm::vec3, Vector3, 2);
            auto& scale = *CHECK_CLASS(glm::vec3, Vector3, 3);

            value = glm::translate({ 1 }, pos) *
                    glm::toMat4(glm::quat{ glm::radians(rot) }) *
                    glm::scale({ 1 }, scale);
        }
    }

    void* memory = lua_newuserdatauv(l, sizeof(glm::mat4x4), 0);
    new (memory) glm::mat4x4{ value };

    luaL_getmetatable(l, Matrix4x4_METATABLE);
    lua_setmetatable(l, -2);

    return 1;
}
