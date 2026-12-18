#include "needle-archive.h"
#include <hedgelib/hh/hl_hh_needle.h>
#include <hedgelib/io/hl_file.h>
#include "hedgelib-helpers.h"

// Taken directly from HedgeLib's HedgeNeedle tool.
std::vector<std::vector<char>> loadNeedleArchive(IFile* file) {
    std::vector<char> fileData{ file->getFileData() };
    const auto rawArc = (hl::hh::needle::raw_archive*)fileData.data();
    std::vector<std::vector<char>> retData{};

    rawArc->endian_swap();

    for (auto& rawArcEntry : *rawArc)
    {
        hl::endian_swap(rawArcEntry.size());

        if (memcmp(rawArcEntry.signature, &hl::hh::needle::signature_model_v5, 8) == 0) {
            void* base;
            hl::u32 offTableOff, offTableCount;

            if (hl::hh::mirage::has_sample_chunk_header_unfixed(rawArcEntry.data()))
            {
                const auto rawHeader = rawArcEntry.data<hl::hh::mirage::sample_chunk::raw_header>();
                base = (rawHeader + 1);
                offTableOff = rawHeader->offTable.get_raw();
                hl::endian_swap(offTableOff);
                offTableCount = rawHeader->offCount;
                hl::endian_swap(offTableCount);
            }
            else
            {
                const auto rawHeader = rawArcEntry.data<hl::hh::mirage::standard::raw_header>();
                auto baseOff = rawHeader->data.get_raw();

                hl::endian_swap(baseOff);
                base = hl::ptradd(rawHeader, baseOff);
                offTableOff = rawHeader->offTable.get_raw();
                hl::endian_swap(offTableOff);
                offTableCount = *hl::ptradd<hl::u32>(rawHeader, offTableOff);
                offTableOff += 4;
                hl::endian_swap(offTableCount);
            }

            hl::hh::mirage::off_table_handle offTable(
                (hl::u32*)(rawArcEntry.data<hl::u8>() + offTableOff),
                offTableCount);

            for (auto off : offTable)
            {
                hl::endian_swap(off);
                auto offPtr = hl::ptradd<hl::off32<void>>(base, off);
                
                *offPtr = hl::off32<void>((hl::u32)(
                    ((std::uintptr_t)offPtr->get()) - ((std::uintptr_t)base)
                ));

                offPtr->endian_swap<true>();
            }

            auto& data = retData.emplace_back();
            data.resize(rawArcEntry.size());
            memcpy(data.data(), rawArcEntry.data(), data.size());
        }
    }

    return retData;
}
