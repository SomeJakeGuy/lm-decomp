#ifndef _8002D4D0_HPP
#define _8002D4D0_HPP

#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Koga/ToolData.hpp"

class RoomInfo {
    void load();
    s8 getThunder(u8);
    s8 getVRbox(u8);
    u8 getLv(u8);
    u32 fn_8002D90C(u8);

    inline u32 getRoomValue(u16 entryIdx, s32 fieldIdx) {
        return mData->getUnsignedValue<u32>(entryIdx, fieldIdx);
    }

    static void loadChandeliers();

    /* 0x000 */ Koga::ToolData* mData;
    /* 0x004 */ s16 mRoomNoRowIdx[256];
    /* 0x204 */ s32 mRoomNoIdx;
    /* 0x208 */ s32 mThunderIdx;
    /* 0x20C */ s32 mVRboxIdx;
    /* 0x210 */ s32 mDustLvIdx;
    /* 0x214 */ s32 mLightColorRIdx;
    /* 0x218 */ s32 mLightColorGIdx;
    /* 0x21C */ s32 mLightColorBIdx;
    /* 0x220 */ s32 mDistanceIdx;
    /* 0x224 */ s32 mLvIdx;
    /* 0x228 */ s32 mSoundEchoParamIdx;
    /* 0x22C */ s32 mSoundRoomSizeIdx;
    /* 0x230 */ s32 mSoundRoomCodeIdx;
};

class EventInfo {
    public:
        EventInfo();
        static void load();

        /* 0x00 */ JGeometry::TVec3f mPos;
        /* 0x0C */ u32 mNum;
        /* 0x10 */ u32 mIfType;
        /* 0x14 */ u32 mArea;
        /* 0x18 */ u32 mStartTime;
        /* 0x1C */ u32 mEndTime;
        /* 0x20 */ u8 mLock;
        /* 0x24 */ u32 mLoad;
        /* 0x28 */ u32 mFlag;
        /* 0x2C */ u32 mDisappearFlag;
        /* 0x30 */ u32 mPlayerStop;
        /* 0x34 */ u32 mParameter;
        /* 0x38 */ u32 mCharacterIdx;
};

#endif
