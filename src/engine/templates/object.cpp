#include "lua-api.h"

DEFINE_CLASS_FUNCTION(Object, GetParameters) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);

    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &object.getHsonObject().parameters);

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, AddVisual) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `addVisual`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `addVisual`. Expected a string for `modelName`, refer to the documentation.");
            return 0;
        }

        const char* modelName = luaL_checkstring(l, 3);
        glm::mat4x4 offset{ 1 };
        if (argc > 2) {
            if (!luaL_testudata(l, 4, Matrix4x4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addVisual`. Expected a Matrix4x4 for `modelOffset`, refer to the documentation.");
                return 0;
            }

            offset = *CHECK_CLASS(glm::mat4x4, Matrix4x4, 4);
        }

        object.addVisual(visualName, modelName, offset);
    }
    else {
        luaL_error(l, "Missing parameters for `addVisual`. Expected atleast a `visualName` and `modelName`, refer to the documentation.");
    }

    return 0;
}
