#ifndef _8002D4D0_HPP
#define _8002D4D0_HPP

#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

class RoomInfo {

};

class EventInfo {
    public:
        EventInfo();

        static void loadEventInfo();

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
