#include "lua-api.h"

DEFINE_CLASS_FUNCTION(Object, GetName) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);

    auto& hsonObject = object.getHsonObject();
    auto name = hsonObject.name.value_or("");
    lua_pushlstring(l, name.data(), name.size());

    return 1;
}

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

DEFINE_CLASS_FUNCTION(Object, AddPrimitiveCube) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveCube`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (!luaL_testudata(l, 3, Vector3_METATABLE)) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveCube`. Expected a Vector3 for `size`, refer to the documentation.");
            return 0;
        }

        glm::vec3 size = *CHECK_CLASS(glm::vec3, Vector3, 3);
        glm::vec4 color{ 1 };

        if (argc > 2) {
            if (!luaL_testudata(l, 4, Vector4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveCube`. Expected a Vector4 for `color`, refer to the documentation.");
                return 0;
            }

            color = *CHECK_CLASS(glm::vec4, Vector4, 4);
        }

        glm::mat4x4 offset{ 1 };

        if (argc > 3) {
            if (!luaL_testudata(l, 5, Matrix4x4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveCube`. Expected a Matrix4x4 for `offset`, refer to the documentation.");
                return 0;
            }

            offset = *CHECK_CLASS(glm::mat4x4, Matrix4x4, 5);
        }

        object.addPrimitiveCube(visualName, { .size = size }, color, offset);
    }
    else {
        luaL_error(l, "Missing parameters for `addVisual`. Expected atleast a `visualName` and `modelName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, RemoveVisual) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `removeVisual`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);
        object.removeVisual(visualName);
    }
    else {
        luaL_error(l, "Missing parameters for `removeVisual`. Expected a `visualName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetVisualMatrix) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setVisualMatrix`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (!luaL_testudata(l, 3, Matrix4x4_METATABLE)) {
            luaL_error(l, "Incorrect parameters for `setVisualMatrix`. Expected a Matrix4x4 for `modelOffset`, refer to the documentation.");
            return 0;
        }

        object.setVisualMatrix(visualName, *CHECK_CLASS(glm::mat4x4, Matrix4x4, 3));
    }
    else {
        luaL_error(l, "Missing parameters for `setVisualMatrix`. Expected a `visualName` and `modelOffset`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetVisualModel) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setVisualModel`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setVisualModel`. Expected a string for `modelName`, refer to the documentation.");
            return 0;
        }

        const char* modelName = luaL_checkstring(l, 3);

        object.setVisualModel(visualName, modelName);
    }
    else {
        luaL_error(l, "Missing parameters for `setVisualModel`. Expected a `visualName` and `modelName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, ClearVisuals) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    
    object.clearVisuals();

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, HasVisual) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `hasVisual`. Expected a string for `visualName`, refer to the documentation.");
            lua_pushboolean(l, false);
            return 1;
        }

        const char* visualName = luaL_checkstring(l, 2);
        lua_pushboolean(l, object.hasVisual(visualName));
    }
    else {
        luaL_error(l, "Missing parameters for `hasVisual`. Expected a `visualName`, refer to the documentation.");
        lua_pushboolean(l, false);
    }

    return 1;
}
