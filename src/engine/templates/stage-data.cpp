#include "lua-api.h"

DEFINE_CLASS_FUNCTION(StageData, GetName) {
    const auto& stage = **CHECK_CLASS(Stage*, StageData, 1);

    const auto& name = stage.stage.name;
    lua_pushlstring(l, name.data(), name.size());

    return 1;
}

DEFINE_CLASS_FUNCTION(StageData, GetAttributes) {
    const auto& stage = **CHECK_CLASS(Stage*, StageData, 1);

    const auto& attributes = stage.stage.attributes;
    const size_t attributeCount = attributes.size();
    lua_createtable(l, attributeCount, 0);
    for (auto x = 0; x < attributeCount; x++) {
        const auto& attribute = attributes[x];
        lua_pushlstring(l, attribute.c_str(), attribute.size());
        lua_rawseti(l, -2, x + 1);
    }

    return 1;
}
