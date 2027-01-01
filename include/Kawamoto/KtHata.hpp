#ifndef KT_HATA_HPP
#define KT_HATA_HPP

#include "types.h"


// Size of 0x14, ignoring further investigation for the sec.
class KtHata {
    public:
        /* 0x8 */ virtual ~KtHata();

        u8 getByte(u32 idx) const { return mFlagData[idx / 8]; }
        u32 getFlag(u32 idx) const { return 1 << idx % 8; }
        bool isFlagOn(u32 idx) const {return (getByte(idx) & getFlag(idx)) != 0; }

        u8* mFlagData;
        u32 _8;
        u32 _C;
        u32 _10;
};

#endif
