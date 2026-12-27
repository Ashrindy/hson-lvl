#include "lua-api.h"
#include "../../app.h"

DEFINE_CLASS_FUNCTION(Object, GetStageData) {
    PUSH_CLASS(StageData, Stage*, &Application::instance->stageManager.loadedStage);

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, GetName) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);

    const auto& hsonObject = object.getHsonObject();
    const auto name = hsonObject.name.value_or("");
    lua_pushlstring(l, name.data(), name.size());

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, GetPosition) {
    const auto& object = **CHECK_CLASS(Object*, Object, 1);

    PUSH_CLASS(Vector3, glm::vec3, object.getPosition());

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, GetRotation) {
    const auto& object = **CHECK_CLASS(Object*, Object, 1);

    PUSH_CLASS(Vector3, glm::vec3, object.getEulerAngles());

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, GetParameters) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);

    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &object.getHsonObject().parameters);

    return 1;
}

DEFINE_CLASS_FUNCTION(Object, AddVisual) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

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

        glm::vec4 color{ 1 };
        if (argc > 3) {
            if (!luaL_testudata(l, 5, Vector4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addVisual`. Expected a Vector4 for `color`, refer to the documentation.");
                return 0;
            }

            color = *CHECK_CLASS(glm::vec4, Vector4, 5);
        }

        object.addVisual(visualName, modelName, offset, color);
    }
    else {
        luaL_error(l, "Missing parameters for `addVisual`. Expected atleast a `visualName` and `modelName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, RemoveVisual) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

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
    const int argc = lua_gettop(l) - 1;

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

DEFINE_CLASS_FUNCTION(Object, SetVisualColor) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setVisualColor`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (!luaL_testudata(l, 3, Vector4_METATABLE)) {
            luaL_error(l, "Incorrect parameters for `setVisualColor`. Expected a Vector4 for `visualColor`, refer to the documentation.");
            return 0;
        }

        object.setVisualColor(visualName, *CHECK_CLASS(glm::vec4, Vector4, 3));
    }
    else {
        luaL_error(l, "Missing parameters for `setVisualColor`. Expected a `visualName` and `visualColor`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetVisualModel) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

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
    const auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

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

DEFINE_CLASS_FUNCTION(Object, AddPrimitiveCube) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    const int argc = lua_gettop(l) - 1;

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
        luaL_error(l, "Missing parameters for `addPrimitiveCube`. Expected atleast a `visualName` and `offset`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetPrimitiveCubeInfo) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveCubeInfo`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (!luaL_testudata(l, 3, Vector3_METATABLE)) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveCubeInfo`. Expected a Vector3 for `size`, refer to the documentation.");
            return 0;
        }

        object.setPrimitiveCubeInfo(visualName, { .size = *CHECK_CLASS(glm::vec3, Vector3, 3) });
    }
    else {
        luaL_error(l, "Missing parameters for `setPrimitiveCubeInfo`. Expected a `visualName` and `size`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, AddPrimitiveSphere) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveSphere`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveSphere`. Expected a float for `radius`, refer to the documentation.");
            return 0;
        }

        float radius = (float)luaL_checknumber(l, 3);
        glm::vec4 color{ 1 };

        if (argc > 2) {
            if (!luaL_testudata(l, 4, Vector4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveSphere`. Expected a Vector4 for `color`, refer to the documentation.");
                return 0;
            }

            color = *CHECK_CLASS(glm::vec4, Vector4, 4);
        }

        glm::mat4x4 offset{ 1 };

        if (argc > 3) {
            if (!luaL_testudata(l, 5, Matrix4x4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveSphere`. Expected a Matrix4x4 for `offset`, refer to the documentation.");
                return 0;
            }

            offset = *CHECK_CLASS(glm::mat4x4, Matrix4x4, 5);
        }

        object.addPrimitiveSphere(visualName, { .radius = radius }, color, offset);
    }
    else {
        luaL_error(l, "Missing parameters for `addPrimitiveSphere`. Expected atleast a `visualName` and `radius`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetPrimitiveSphereInfo) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveSphereInfo`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveSphereInfo`. Expected a float for `radius`, refer to the documentation.");
            return 0;
        }

        float radius = (float)luaL_checknumber(l, 3);

        object.setPrimitiveSphereInfo(visualName, { .radius = radius });
    }
    else {
        luaL_error(l, "Missing parameters for `setPrimitiveSphereInfo`. Expected a `visualName` and `radius`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, AddPrimitiveCylinder) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveCylinder`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveCylinder`. Expected a float for `radius`, refer to the documentation.");
            return 0;
        }

        float radius = (float)luaL_checknumber(l, 3);

        if (lua_type(l, 4) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `addPrimitiveCylinder`. Expected a float for `height`, refer to the documentation.");
            return 0;
        }

        float height = (float)luaL_checknumber(l, 4);

        glm::vec4 color{ 1 };

        if (argc > 3) {
            if (!luaL_testudata(l, 5, Vector4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveCylinder`. Expected a Vector4 for `color`, refer to the documentation.");
                return 0;
            }

            color = *CHECK_CLASS(glm::vec4, Vector4, 5);
        }

        glm::mat4x4 offset{ 1 };

        if (argc > 4) {
            if (!luaL_testudata(l, 6, Matrix4x4_METATABLE)) {
                luaL_error(l, "Incorrect parameters for `addPrimitiveCylinder`. Expected a Matrix4x4 for `offset`, refer to the documentation.");
                return 0;
            }

            offset = *CHECK_CLASS(glm::mat4x4, Matrix4x4, 6);
        }

        object.addPrimitiveCylinder(visualName, { .radius = radius, .height = height }, color, offset);
    }
    else {
        luaL_error(l, "Missing parameters for `addPrimitiveCylinder`. Expected atleast a `visualName`, `radius` and `height`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetPrimitiveCylinderInfo) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveCylinderInfo`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (lua_type(l, 3) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveCylinderInfo`. Expected a float for `radius`, refer to the documentation.");
            return 0;
        }

        float radius = (float)luaL_checknumber(l, 3);

        if (lua_type(l, 4) != LUA_TNUMBER) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveCylinderInfo`. Expected a float for `height`, refer to the documentation.");
            return 0;
        }

        float height = (float)luaL_checknumber(l, 4);

        object.setPrimitiveCylinderInfo(visualName, { .radius = radius, .height = height });
    }
    else {
        luaL_error(l, "Missing parameters for `setPrimitiveCylinderInfo`. Expected a `visualName`, `radius` and `height`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, GetPrimitiveType) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `getPrimitiveType`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        lua_pushinteger(l, (int)object.getPrimitiveType(visualName));
        return 1;
    }
    else {
        luaL_error(l, "Missing parameters for `getPrimitiveType`. Expected a `visualName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, GetPrimitiveColor) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `getPrimitiveColor`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        PUSH_CLASS(Vector4, glm::vec4, object.getPrimitiveColor(visualName));
        return 1;
    }
    else {
        luaL_error(l, "Missing parameters for `getPrimitiveColor`. Expected a `visualName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, SetPrimitiveMatrix) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc > 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveMatrix`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        if (!luaL_testudata(l, 3, Matrix4x4_METATABLE)) {
            luaL_error(l, "Incorrect parameters for `setPrimitiveMatrix`. Expected a Matrix4x4 for `offset`, refer to the documentation.");
            return 0;
        }

        object.setPrimitiveMatrix(visualName, *CHECK_CLASS(glm::mat4x4, Matrix4x4, 3));
    }
    else {
        luaL_error(l, "Missing parameters for `setPrimitiveMatrix`. Expected a `visualName` and `offset`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, RemovePrimitive) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `removePrimitive`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        object.removePrimitive(visualName);
    }
    else {
        luaL_error(l, "Missing parameters for `removePrimitive`. Expected a `visualName`, refer to the documentation.");
    }

    return 0;
}

DEFINE_CLASS_FUNCTION(Object, HasPrimitive) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);
    int argc = lua_gettop(l) - 1;

    if (argc >= 1) {
        if (lua_type(l, 2) != LUA_TSTRING) {
            luaL_error(l, "Incorrect parameters for `hasPrimitive`. Expected a string for `visualName`, refer to the documentation.");
            return 0;
        }

        const char* visualName = luaL_checkstring(l, 2);

        lua_pushboolean(l, object.hasPrimitive(visualName));
        return 1;
    }
    else {
        luaL_error(l, "Missing parameters for `hasPrimitive`. Expected a `visualName`, refer to the documentation.");
    }

    return 0;
}
