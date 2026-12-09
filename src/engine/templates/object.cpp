#include "lua-api.h"

DEFINE_CLASS_FUNCTION(Object, GetParameters) {
    auto& object = **CHECK_CLASS(Object*, Object, 1);

    PUSH_CLASS(Parameters, hl::radix_tree<hl::hson::parameter>*, &object.getHsonObject().parameters);

    return 1;
}
