#pragma once
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>

// Taken from HE2-SDK/universal-cslib

namespace densitypointcloud {
    struct Instance {
        hl::vec3 position;
        int unk0;
        hl::vec3 scale;
        int unk1;
        hl::quat rotation;
        int unk2[4];
        int unk3;
        int densitySettingReferenceId;
        int unk4;
        int unk5[2];
    
        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };
        
    struct DensityPointCloud {
        unsigned int magic;
        unsigned int version;
        long long unk0;
        hl::off64<Instance> instances;
        unsigned int instanceCount;
    
        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };
}
