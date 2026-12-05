#pragma once
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>

namespace pointcloud {
    struct Point {
        hl::off64<const char> instanceName;
        hl::off64<const char> resourceName;
        hl::vec3 position;
        hl::vec3 rotation;
        int rotationOrder;
        hl::vec3 scale;
        long long unk;

        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct PointCloud {
        int magic;
        int version;
        hl::off64<Point> points;
        int count;

        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };
}
