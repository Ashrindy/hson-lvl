#pragma once

// Should be an inline function technically, but this is gonna be always inlined, otherwise there'd be unnecessary work on the CPU.
#define LOAD_HEDGELIB_FORMAT(TYPE, NAME, DATA) \
    TYPE NAME{}; \
    NAME.fix(DATA); \
    NAME.parse(DATA, "");

#define CONV_HL_MATH(TYPE, NAME) *(TYPE*)&NAME
