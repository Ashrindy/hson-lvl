#pragma once
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>

// Taken from HE2-SDK/universal-cslib

namespace densitysetting {
    enum class ModelFlag : unsigned int {
        IS_SHADOW_CASTER,
        NO_SHADOW_CAST
    };

    struct Model {
        hl::off64<const char> name;
        ModelFlag flags;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct LodGroup {
        unsigned int footPoint;
        unsigned int flags;
        unsigned int lodGroupReferenceOffset; // offset in lod group references
        unsigned int lodGroupReferenceCount;
        unsigned int collisionDataIndex1;
        unsigned int collisionDataIndex2;
        unsigned int shadowLodGroupReferenceOffset; // offset in lod group references
        unsigned int shadowLodGroupReferenceCount;
        float angle;
        hl::vec3 offset;
        hl::vec3 aabb;
        unsigned int id;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct LodGroupReference {
        unsigned int index;
        float length;
        unsigned int flags;
        unsigned int padding1;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct Biome {
        unsigned int flags;
        unsigned int biomeReferenceOffset;
        unsigned int biomeReferenceCount;
        unsigned int minBiomeReferenceOffset;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct BiomeReference {
        unsigned int index;
        unsigned int flags;
        unsigned int probability;
        unsigned int copyFootPoint;
        float scaleMin;
        float scaleMax;
        unsigned int hsvPh;
        unsigned int hsvSv;
        unsigned int upper;
        unsigned int padding1;
        unsigned int padding2;
        unsigned int padding3;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct Unk6Data {
        hl::off64<const char> name;
        unsigned int unk1;
        unsigned int unk2;
        unsigned int unk3;
        unsigned int unk4;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct CollisionData {
        hl::vec3 offset;
        hl::quat rotation;
        float radius;
        unsigned int hitFlags;
        unsigned int attri;
        float param[4];
        unsigned char idUpperType;
        unsigned char idUpperUnk1;
        unsigned short idUpperUnk2;
        unsigned int idLower;
        int soundEffectIndex;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct DensitySetting {
        unsigned int magic;
        unsigned int version;
        float width;
        float height;
        unsigned int unk1;
        unsigned int unk2;
        unsigned int lodUnks[32];
        float lodRanges[32];
        const char* areaTexture;
        const char* layerTexture;
        const char* colorTexture;
        const char* scaleTexture;
        hl::off64<Model> models;
        int modelCount;
        hl::off64<LodGroup> lodGroups;
        int lodGroupCount;
        hl::off64<LodGroupReference> lodGroupReferences;
        int lodGroupReferenceCount;
        hl::off64<Biome> biomes;
        int biomeCount;
        hl::off64<BiomeReference> biomeReferences;
        int biomeReferenceCount;
        hl::off64<Unk6Data> unk6s;
        int unk6Count;
        hl::off64<CollisionData> collisionDatas;
        int collisionDataCount;
        hl::off64<hl::off64<const char>> collisionResources;
        int collisionResourceCount;
        hl::off64<unsigned int> unk8;
        int unk8Count;
        hl::off64<char> unk9s;
        int unk9Count;
        hl::off64<char> unk10s;
        int unk10Count;
        hl::off64<char> unk11s;
        int unk11Count;
        hl::off64<char> unk12s;
        int unk12Count;
        hl::off64<int> lodGroupSoundEffectIndices;
        int lodGroupSoundEffectIndexCount;
        hl::off64<hl::off64<const char>> soundEffects;
        int soundEffectCount;

        template<bool swapOffsets = true> inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };
}
