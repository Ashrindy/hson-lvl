#pragma once
#ifdef WIN32
#include <lua.hpp>
#else
#include <lua5.4/lua.hpp>
#include <lua5.4/lauxlib.h>
#endif
#include "../object-manager.h"
#include "../stage-manager.h"
#include "../../io/gismo.h"
#include <hedgelib/sets/hl_hson.h>

#define CHECK_CLASS(TYPE, LUANAME, INDEX) (TYPE*)luaL_checkudata(l, INDEX, LUANAME##_METATABLE)
#define DECLARE_CLASS(TYPE, LUANAME) static constexpr const char* LUANAME##_METATABLE = #LUANAME;
#define DECLARE_FUNCTION(FUNCNAME) int FUNCNAME(lua_State* l);
#define DECLARE_CLASS_FUNCTION(LUANAME, FUNCNAME) int LUANAME##_##FUNCNAME(lua_State* l);
#define DECLARE_CLASS_CONSTRUCTOR(LUANAME) int LUANAME##_New(lua_State* l);
#define DECLARE_CLASS_DESTRUCTOR(LUANAME) int LUANAME##_GC(lua_State* l);

#define FUNCTION(FUNCNAME, LUAFUNCNAME) lua_pushcfunction(l, FUNCNAME); lua_setglobal(l, #LUAFUNCNAME);

#define PUSH_CLASS(LUANAME, TYPE, VALUE) TYPE* LUANAME##UserData = (TYPE*)lua_newuserdatauv(l, sizeof(TYPE), 0); \
    new (LUANAME##UserData) TYPE{ VALUE }; \
    luaL_getmetatable(l, LUANAME##_METATABLE); \
    lua_setmetatable(l, -2);

#define DEFINE_CLASS_FUNCTION(LUANAME, FUNCNAME) int LUANAME##_##FUNCNAME(lua_State* l)
#define DEFINE_FUNCTION(FUNCNAME) int FUNCNAME(lua_State* l)
#define DEFINE_CLASS_CONSTRUCTOR(LUANAME) int LUANAME##_New(lua_State* l)
#define DEFINE_CLASS_DESTRUCTOR(LUANAME) int LUANAME##_GC(lua_State* l)

#define DEFINE_CLASS(LUANAME, REGISTER_BODY) { \
	luaL_newmetatable(l, LUANAME##_METATABLE); \
	REGISTER_BODY \
}
#define CLASS_OPERATORS(REGISTER_BODY) REGISTER_BODY
#define CLASS_FUNCTIONS(REGISTER_BODY) { \
    lua_newtable(l); \
    REGISTER_BODY \
    lua_setfield(l, -2, "__index"); \
    lua_pop(l, 1); \
}
#define CLASS_FUNCTION(LUANAME, FUNCNAME, LUAFUNCNAME) lua_pushcfunction(l, LUANAME##_##FUNCNAME); lua_setfield(l, -2, #LUAFUNCNAME);
#define CLASS_CONSTRUCTOR(LUANAME) { \
    lua_newtable(l); \
    lua_pushcfunction(l, LUANAME##_New); \
    lua_setfield(l, -2, "new"); \
    lua_setglobal(l, #LUANAME); \
}
#define CLASS_DESTRUCTOR(LUANAME) { \
    lua_newtable(l); \
    lua_pushcfunction(l, LUANAME##_GC); \
    lua_setfield(l, -2, "__gc"); \
}

#define DEFINE_ENUM(LUANAME, REGISTER_BODY) lua_newtable(l); \
    REGISTER_BODY \
    lua_setglobal(l, #LUANAME);

#define DEFINE_ENUM_VALUE(LUANAME, NAME) lua_pushinteger(l, (int)NAME); \
    lua_setfield(l, -2, #LUANAME);

// Declarations
DECLARE_CLASS(glm::vec3, Vector3)
DECLARE_CLASS_CONSTRUCTOR(Vector3)

DECLARE_CLASS(glm::vec4, Vector4)
DECLARE_CLASS_CONSTRUCTOR(Vector4)

DECLARE_CLASS(glm::mat4x4, Matrix4x4)
DECLARE_CLASS_CONSTRUCTOR(Matrix4x4)

DECLARE_CLASS(Stage, StageData)
DECLARE_CLASS_FUNCTION(StageData, GetName)
DECLARE_CLASS_FUNCTION(StageData, GetAttributes)

DECLARE_CLASS(hl::radix_tree<hl::hson::parameter>, Parameters)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterBool)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterFloat)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterInt)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterUInt)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterString)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterArray)
DECLARE_CLASS_FUNCTION(Parameters, GetParameterObject)

DECLARE_CLASS(Object, Object)
DECLARE_CLASS_FUNCTION(Object, GetStageData)
DECLARE_CLASS_FUNCTION(Object, GetName)
DECLARE_CLASS_FUNCTION(Object, GetPosition)
DECLARE_CLASS_FUNCTION(Object, GetRotation)
DECLARE_CLASS_FUNCTION(Object, GetParameters)
DECLARE_CLASS_FUNCTION(Object, AddVisual)
DECLARE_CLASS_FUNCTION(Object, RemoveVisual)
DECLARE_CLASS_FUNCTION(Object, SetVisualMatrix)
DECLARE_CLASS_FUNCTION(Object, SetVisualColor)
DECLARE_CLASS_FUNCTION(Object, SetVisualModel)
DECLARE_CLASS_FUNCTION(Object, ClearVisuals)
DECLARE_CLASS_FUNCTION(Object, HasVisual)
DECLARE_CLASS_FUNCTION(Object, AddPrimitiveCube)
DECLARE_CLASS_FUNCTION(Object, SetPrimitiveCubeInfo)
DECLARE_CLASS_FUNCTION(Object, AddPrimitiveSphere)
DECLARE_CLASS_FUNCTION(Object, SetPrimitiveSphereInfo)
DECLARE_CLASS_FUNCTION(Object, AddPrimitiveCylinder)
DECLARE_CLASS_FUNCTION(Object, SetPrimitiveCylinderInfo)
DECLARE_CLASS_FUNCTION(Object, GetPrimitiveType)
DECLARE_CLASS_FUNCTION(Object, GetPrimitiveColor)
DECLARE_CLASS_FUNCTION(Object, SetPrimitiveMatrix)
DECLARE_CLASS_FUNCTION(Object, RemovePrimitive)
DECLARE_CLASS_FUNCTION(Object, HasPrimitive)

DECLARE_CLASS(Gismo, Gismo)
DECLARE_CLASS_CONSTRUCTOR(Gismo)
DECLARE_CLASS_DESTRUCTOR(Gismo)
DECLARE_CLASS_FUNCTION(Gismo, GetModelName)

DECLARE_FUNCTION(LuaPrint)

static void registerAPI(lua_State* l) {
    FUNCTION(LuaPrint, print)

    DEFINE_CLASS(
        Vector3,
        CLASS_FUNCTIONS()
        CLASS_CONSTRUCTOR(Vector3)
    );
    DEFINE_CLASS(
        Vector4,
        CLASS_FUNCTIONS()
        CLASS_CONSTRUCTOR(Vector4)
    );
    DEFINE_CLASS(
        Matrix4x4,
        CLASS_FUNCTIONS()
        CLASS_CONSTRUCTOR(Matrix4x4)
    );
    DEFINE_CLASS(
        StageData,
        CLASS_FUNCTIONS(
            CLASS_FUNCTION(StageData, GetName,         getName)
            CLASS_FUNCTION(StageData, GetAttributes,   getAttributes)
        )
    );
    DEFINE_CLASS(
        Parameters,
        CLASS_FUNCTIONS(
            CLASS_FUNCTION(Parameters, GetParameterBool,    getParameterBool)
            CLASS_FUNCTION(Parameters, GetParameterFloat,   getParameterFloat)
            CLASS_FUNCTION(Parameters, GetParameterInt,     getParameterInt)
            CLASS_FUNCTION(Parameters, GetParameterUInt,    getParameterUInt)
            CLASS_FUNCTION(Parameters, GetParameterString,  getParameterString)
            CLASS_FUNCTION(Parameters, GetParameterArray,   getParameterArray)
            CLASS_FUNCTION(Parameters, GetParameterObject,  getParameterObject)
        )
    );
    DEFINE_CLASS(
        Object,
        CLASS_FUNCTIONS(
            CLASS_FUNCTION(Object, GetStageData, getStageData)
            CLASS_FUNCTION(Object, GetName, getName)
            CLASS_FUNCTION(Object, GetPosition, getPosition)
            CLASS_FUNCTION(Object, GetRotation, getRotation)
            CLASS_FUNCTION(Object, GetParameters, getParameters)
            CLASS_FUNCTION(Object, AddVisual, addVisual)
            CLASS_FUNCTION(Object, RemoveVisual, removeVisual)
            CLASS_FUNCTION(Object, SetVisualMatrix, setVisualMatrix)
            CLASS_FUNCTION(Object, SetVisualColor, setVisualColor)
            CLASS_FUNCTION(Object, SetVisualModel, setVisualModel)
            CLASS_FUNCTION(Object, ClearVisuals, clearVisuals)
            CLASS_FUNCTION(Object, HasVisual, hasVisual)
            CLASS_FUNCTION(Object, AddPrimitiveCube, addPrimitiveCube)
            CLASS_FUNCTION(Object, SetPrimitiveCubeInfo, setPrimitiveCubeInfo)
            CLASS_FUNCTION(Object, AddPrimitiveSphere, addPrimitiveSphere)
            CLASS_FUNCTION(Object, SetPrimitiveSphereInfo, setPrimitiveSphereInfo)
            CLASS_FUNCTION(Object, AddPrimitiveCylinder, addPrimitiveCylinder)
            CLASS_FUNCTION(Object, SetPrimitiveCylinderInfo, setPrimitiveCylinderInfo)
            CLASS_FUNCTION(Object, GetPrimitiveType, getPrimitiveType)
            CLASS_FUNCTION(Object, GetPrimitiveColor, getPrimitiveColor)
            CLASS_FUNCTION(Object, SetPrimitiveMatrix, setPrimitiveMatrix)
            CLASS_FUNCTION(Object, RemovePrimitive, removePrimitive)
            CLASS_FUNCTION(Object, HasPrimitive, hasPrimitive)
        )
    );
    DEFINE_CLASS(
        Gismo,
        CLASS_FUNCTIONS(
            CLASS_FUNCTION(Gismo, GetModelName, getModelName)
        )
        CLASS_CONSTRUCTOR(Gismo)
        CLASS_DESTRUCTOR(Gismo)
    );
    DEFINE_ENUM(
        HSONLVLPrimitiveType,
        DEFINE_ENUM_VALUE(CUBE, Primitive::Type::CUBE)
        DEFINE_ENUM_VALUE(SPHERE, Primitive::Type::SPHERE)
        DEFINE_ENUM_VALUE(CYLINDER, Primitive::Type::CYLINDER)
    );
}
