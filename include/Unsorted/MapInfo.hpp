#ifndef _8002D4D0_HPP
#define _8002D4D0_HPP

#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Koga/ToolData.hpp"
#include "Unsorted/EventScript.hpp"

#define MAX_OBJS 150

class RoomInfo {
    public:
        void load();
        s8 getThunder(u8);
        s8 getVRbox(u8);
        u8 getLv(u8);
        u32 fn_8002D90C(u8);

        static void fn_8002EA70(); // probably an init
        static s8 getDustLv(u8);

        inline u32 getRoomValue(u16 entryIdx, s32 fieldIdx) {
            return mData->getUnsignedValue<u32>(entryIdx, fieldIdx);
        }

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
        inline EventInfo();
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

class ChandelierInfo {
    public:
        static void load();

        /* 0x0 */ Vec mPos;
        /* 0xC */ f32 mScale;
};

class FurnitureInfo {
    public:
        inline FurnitureInfo();
        void load();
        u8 getActiveFurniture(u8, u16*);
        void getDmdName(u16, char*);
        void loadEntry(u16);

        static void init();
        static void fn_8002ECCC();


        inline u32 getUnsignedIntValue(u16 entryIdx, s32 fieldIdx) {
            return mData->getUnsignedValue<u32>(entryIdx, fieldIdx);
        }

        inline f32 getFloatValue(s32 entryIdx, s32 fieldIdx) {
            return mData->getFloatValue(entryIdx, fieldIdx);
        }

        inline bool getBoolValue(s32 entryIdx, s32 fieldIdx) {
            return mData->getBoolValue(entryIdx, fieldIdx);
        }

        inline const char* getStringValue(s32 entryIdx, s32 fieldIdx) {
            return mData->getStringValue(entryIdx, fieldIdx);
        }

        inline s8 isActive(u32 appearFlag, u32 disappearFlag) {
            if (appearFlag != 0 && !EventScript::checkFlag(appearFlag)) {
                return 0;
            }

            if (disappearFlag != 0 && EventScript::checkFlag(disappearFlag)) {
                return 0;
            }

            return 1;
        }

        /* 0x00 */ Koga::ToolData* mData;
        /* 0x04 */ s32 mNumEntries;
        /* 0x08 */ s32 mPosXIdx;
        /* 0x0C */ s32 mPosYIdx;
        /* 0x10 */ s32 mPosZIdx;
        /* 0x14 */ s32 mDirXIdx;
        /* 0x18 */ s32 mDirYIdx;
        /* 0x1C */ s32 mDirZIdx;
        /* 0x20 */ s32 mDmdNameIdx;
        /* 0x24 */ s32 mRoomNoIdx;
        /* 0x28 */ s32 mFurnitureXIdx;
        /* 0x2C */ s32 mFurnitureYIdx;
        /* 0x30 */ s32 mFurnitureZIdx;
        /* 0x34 */ s32 mMoveIdx;
        /* 0x38 */ s32 mMoveLevelIdx;
        /* 0x3C */ s32 mNotTransparentIdx;
        /* 0x40 */ s32 mArg0Idx;
        /* 0x44 */ s32 mArg1Idx;
        /* 0x48 */ s32 mArg2Idx;
        /* 0x4C */ s32 mGenerateIdx;
        /* 0x50 */ s32 mAppearFlagIdx;
        /* 0x54 */ s32 mDisappearFlagIdx;
        /* 0x58 */ s32 mFurnitureSoundIdx;
        /* 0x5C */ s32 mTelesaHideIdx;
        /* 0x60 */ s32 mTelesaAppearIdx;
        /* 0x64 */ s32 mItemTableIdx;
        /* 0x68 */ s32 mGenerateNumIdx;
        /* 0x6C */ s32 mSheetIdx;
        /* 0x70 */ s32 mSheetGumIdx;
        /* 0x74 */ s32 mSheetTextureIdx;
        /* 0x78 */ s32 mCounterIdx;
        /* 0x7C */ s32 mAccessNameIdx;
        /* 0x80 */ s32 mItemOffsetYIdx;
        /* 0x84 */ Vec mPos;
        /* 0x90 */ Vec mDir;
        /* 0x9C */ u32 mFurnitureX;
        /* 0xA0 */ u32 mFurnitureY;
        /* 0xA4 */ u32 mFurnitureZ;
        /* 0xA8 */ s32 mMoveLvl;
        /* 0xAC */ s32 mMove;
        /* 0xB0 */ s32 mNotTransparent;
        /* 0xB4 */ f32 mArg0;
        /* 0xB8 */ f32 mArg1;
        /* 0xBC */ f32 mArg2;
        /* 0xC0 */ u32 mGenerate;
        /* 0xC4 */ u32 mGenerateNum;
        /* 0xC8 */ u32 mAppearFlag;
        /* 0xCC */ u32 mDisappearFlag;
        /* 0xD0 */ u32 mFurnitureSound;
        /* 0xD4 */ u32 mTelesaHide;
        /* 0xD8 */ u32 mTelesaAppear;
        /* 0xDC */ u32 mRoomNo;
        /* 0xE0 */ u32 mItemTable;
        /* 0xE4 */ u32 mSheet;
        /* 0xE8 */ bool mSheetGum;
        /* 0xEC */ u32 mSheetTexture;
        /* 0xF0 */ u32 mCounter;
        /* 0xF4 */ const char* mAccessName;
        /* 0xF8 */ f32 mItemOffsetY;
};

extern FurnitureInfo gFurnitureInfo;
extern RoomInfo gRoomInfo;

#endif
