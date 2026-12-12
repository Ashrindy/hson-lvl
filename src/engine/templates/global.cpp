#include "lua-api.h"

DEFINE_FUNCTION(LuaPrint) {
    int argc = lua_gettop(l);

    std::string finalPrint{ "(Lua) " };

    for (int i = 1; i <= argc; i++) {
        bool isLast = i == argc;

        if (lua_isstring(l, i)) {
            const char* value = luaL_checkstring(l, i);
            finalPrint += value;
        }
        else {
            int type = lua_type(l, i);
            switch (type) {
            case LUA_TNUMBER:
                finalPrint += std::to_string(luaL_checknumber(l, i));
                break;
            }
        }

        if (!isLast) 
            finalPrint += '\t';
    }

    INFO_LOG(finalPrint);
    
    return 0;
}
