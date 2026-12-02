#pragma once
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>

struct Point {
    hl::off64<const char> instanceName;
    hl::off64<const char> resourceName;
    hl::vec3 position;
    hl::vec3 rotation;
    int rotationOrder;
    hl::vec3 scale;
    long long unk;

    template<bool swapOffsets = true>
	inline void endian_swap() noexcept
	{
		hl::endian_swap<swapOffsets>(instanceName);
		hl::endian_swap<swapOffsets>(resourceName);
		hl::endian_swap(position);
		hl::endian_swap(rotation);
		hl::endian_swap(rotationOrder);
		hl::endian_swap(scale);
		hl::endian_swap(unk);
	}

    inline void fix(hl::bina::endian_flag endianFlag) {
        
    }
};
HL_STATIC_ASSERT_SIZE(Point, 0x40);

struct PointCloud {
    int magic;
    int version;
    hl::off64<Point> points;
    int count;

    template<bool swapOffsets = true>
	inline void endian_swap() noexcept
	{
		hl::endian_swap(magic);
		hl::endian_swap(version);
		hl::endian_swap<swapOffsets>(points);
	}

    inline void fix(hl::bina::endian_flag endianFlag) {

    }
};
HL_STATIC_ASSERT_SIZE(PointCloud, 0x18);
