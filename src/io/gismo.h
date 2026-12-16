#pragma once
#include <hedgelib/io/hl_bina.h>
#include <hedgelib/hl_memory.h>
#include <hedgelib/hl_math.h>
#include "ifile.h"

namespace gismo {
    struct GismoBasicParam {
        hl::off64<const char> modelName;
        hl::off64<const char> skeletonName;
        bool noInstance;

        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };

    struct GismoDesign {
        float rangeIn;
        float rangeOut;
        GismoBasicParam basicParam;
        /*GismoCollision collision;*/
        /*GismoRigidBody rigidBody;*/
        /*ReactionData reactionIdle;*/
        /*ReactionData reactionEnter;*/
        /*ReactionData reactionLeave;*/
        /*ReactionData reactionStay;*/
        /*ReactionData reactionDamage;*/
        /*bool ignoreMeteorShowerAndRespawnOnReenterRange;*/

        template<bool swapOffsets = true>
        inline void endian_swap() noexcept {}
        inline void fix(hl::bina::endian_flag endianFlag) {}
    };
}

class Gismo {
public:
    std::vector<char> fileData{};
    gismo::GismoDesign* data{ nullptr };

    void init(IFile* file);
    inline const char* getModelName() const {
        if (data) return data->basicParam.modelName.get();
        return "";
    }
};
