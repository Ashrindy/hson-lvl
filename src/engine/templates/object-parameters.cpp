#include "lua-api.h"

DEFINE_CLASS_FUNCTION(Parameters, GetParameterFloat) {
    auto& params = **CHECK_CLASS(hl::radix_tree<hl::hson::parameter>*, Parameters, 1);

    const char* paramName = luaL_checkstring(l, 2);

    lua_pushnumber(l, params[paramName].value_floating());

    return 1;
}

DEFINE_CLASS_FUNCTION(Parameters, GetParameterInt) {
    auto& params = **CHECK_CLASS(hl::radix_tree<hl::hson::parameter>*, Parameters, 1);

    const char* paramName = luaL_checkstring(l, 2);

    lua_pushinteger(l, params[paramName].value_int());

    return 1;
}

DEFINE_CLASS_FUNCTION(Parameters, GetParameterUInt) {
    auto& params = **CHECK_CLASS(hl::radix_tree<hl::hson::parameter>*, Parameters, 1);

    const char* paramName = luaL_checkstring(l, 2);

    lua_pushinteger(l, (lua_Integer)params[paramName].value_int());

    return 1;
}

DEFINE_CLASS_FUNCTION(Parameters, GetParameterString) {
    auto& params = **CHECK_CLASS(hl::radix_tree<hl::hson::parameter>*, Parameters, 1);

    const char* paramName = luaL_checkstring(l, 2);

    auto stringValue = params[paramName].value_string();
    lua_pushlstring(l, stringValue.c_str(), stringValue.size());

    return 1;
}
