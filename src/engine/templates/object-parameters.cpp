#include "lua-api.h"

#define GET_PARAMETER(FUNCNAME, FUNCTIONBODY) DEFINE_CLASS_FUNCTION(Parameters, FUNCNAME) { \
    auto& params = **CHECK_CLASS(hl::radix_tree<hl::hson::parameter>*, Parameters, 1); \
    const char* paramName = luaL_checkstring(l, 2); \
    FUNCTIONBODY; \
    return 1; \
}

GET_PARAMETER(GetParameterBool, lua_pushboolean(l, params[paramName].value_bool()))
GET_PARAMETER(GetParameterFloat, lua_pushnumber(l, params[paramName].value_floating()))
GET_PARAMETER(GetParameterInt, lua_pushinteger(l, params[paramName].value_int()))
GET_PARAMETER(GetParameterUInt, lua_pushinteger(l, (lua_Integer)params[paramName].value_uint()))
GET_PARAMETER(GetParameterString, {
    auto stringValue = params[paramName].value_string();
    lua_pushlstring(l, stringValue.c_str(), stringValue.size());
})

GET_PARAMETER(GetParameterArray, {
    auto arrayValue = params[paramName].value_array();
    lua_createtable(l, arrayValue.size(), 0);

    for (auto x = 0; x < arrayValue.size(); x++) {
        auto& value = arrayValue[x];
        switch (value.type()) {
        case hl::hson::parameter_type::boolean: lua_pushboolean(l, value.value_bool()); break;
        case hl::hson::parameter_type::signed_integer: lua_pushinteger(l, value.value_int()); break;
        case hl::hson::parameter_type::unsigned_integer: lua_pushinteger(l, (lua_Integer)value.value_uint()); break;
        case hl::hson::parameter_type::floating: lua_pushnumber(l, value.value_floating()); break;
        case hl::hson::parameter_type::string: {
            const auto& stringValue = value.value_string();
            lua_pushlstring(l, stringValue.c_str(), stringValue.size());
            break;
        }
        case hl::hson::parameter_type::object:
            PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &value.value_object());
            break;
        }
        lua_rawseti(l, -2, x + 1);
    }
})

GET_PARAMETER(GetParameterObject, {
    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &params[paramName].value_object());
})
