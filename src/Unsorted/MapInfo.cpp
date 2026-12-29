#include <string.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Unsorted/MapInfo.hpp"
#include "System/Scenes/MainGameScene.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Unsorted/Event.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/ToolData.hpp"
#include "macros.h"

dummy_float_data()
enemies_float_data()

RoomInfo gRoomInfo;
FurnitureInfo gFurnitureInfo;

void RoomInfo::load() {
    for (int i = 0; i < 256; i++) {
        mRoomNoRowIdx[i] = -1;
    }

    Koga::ToolData* pRoomInfo = Koga::GameModeUtil::getJmpResource("RoomInfo");
    mData = pRoomInfo;
    if (pRoomInfo == nullptr) {
        return;
    }

    mData->searchItemInfo("name");
    mRoomNoIdx = mData->searchItemInfo("RoomNo");
    mThunderIdx = mData->searchItemInfo("Thunder");
    mVRboxIdx = mData->searchItemInfo("VRbox");
    mDustLvIdx = mData->searchItemInfo("DustLv");
    mLightColorRIdx = mData->searchItemInfo("LightColorR");
    mLightColorGIdx = mData->searchItemInfo("LightColorG");
    mLightColorBIdx = mData->searchItemInfo("LightColorB");
    mDistanceIdx = mData->searchItemInfo("Distance");
    mLvIdx = mData->searchItemInfo("Lv");
    mSoundEchoParamIdx = mData->searchItemInfo("sound_echo_parameter");
    mSoundRoomSizeIdx = mData->searchItemInfo("sound_room_size");
    mSoundRoomCodeIdx = mData->searchItemInfo("sound_room_code");

    for (s32 i = 0; i < mData->getDataEntryNum(); i++) {
        u16 idx = i;
        u32 room = getRoomValue(idx, mRoomNoIdx);
        mRoomNoRowIdx[room] = i;
        if (getRoomValue(idx, mDustLvIdx) != 0) {
            fn_800126CC(room, 1);
        }
    }
}

s8 RoomInfo::getThunder(u8 roomNo) {
    if (mRoomNoRowIdx[roomNo] == -1) {
        return 0;
    }

    return getRoomValue(mRoomNoRowIdx[roomNo], mThunderIdx);
}

s8 RoomInfo::getVRbox(u8 roomNo) {
    if (mRoomNoRowIdx[roomNo] == -1) {
        return 0;
    }

    return getRoomValue(mRoomNoRowIdx[roomNo], mVRboxIdx);
}

u8 RoomInfo::getLv(u8 roomNo) {
    if (mRoomNoRowIdx[roomNo] == -1) {
        return 1;
    }

    return getRoomValue(mRoomNoRowIdx[roomNo], mLvIdx);
}

u32 RoomInfo::fn_8002D90C(u8 roomNo) {
    s32 roomIdx = mRoomNoRowIdx[roomNo];
    if (roomIdx == -1) {
        return 0;
    }

    if (MainGameScene::sCurMapNo == 2 && roomIdx == 41 && fn_80037700()) {
        return 640;
    }

    u32 echoParam = getRoomValue(roomIdx, mSoundEchoParamIdx);
    u32 roomSize = getRoomValue(roomIdx, mSoundRoomSizeIdx);
    u32 roomCode = getRoomValue(roomIdx, mSoundRoomCodeIdx);
    return fn_8018D48C(echoParam, roomSize, roomCode, 0);;
}

EventInfo::EventInfo() {
    mIfType = 0;
    mArea = 0;
    mStartTime = 0;
    mEndTime = 0;
    mLoad = 0;
    mFlag = 0;
    mDisappearFlag = 0;
    mLock = 0;
    mPlayerStop = 0;
}

void EventInfo::load() {
    s32 eventNums;
    EventInfo data;
    Koga::ToolData* pEventInfo = Koga::GameModeUtil::getJmpResource("EventInfo");

    if (pEventInfo == nullptr) {
        Event::init(0);
        return;
    }

    Event::init(pEventInfo->getDataEntryNum());
    for (eventNums = 0; eventNums < pEventInfo->getDataEntryNum(); eventNums++) {
        const char* name;
        u32 startHour = 0, startMin = 0, endHour = 0, endMin = 0;
        u16 currNum = eventNums;
        Koga::ToolDataIter iter(pEventInfo, currNum);

        iter.getValueUnchecked("pos_x", &data.mPos.x);
        iter.getValueUnchecked("pos_y", &data.mPos.y);
        iter.getValueUnchecked("pos_z", &data.mPos.z);
        
        iter.getValueUnchecked("EventNo", &data.mNum);
        iter.getValueUnchecked("EventIf", &data.mIfType);
        iter.getValueUnchecked("EventArea", &data.mArea);

        iter.getValueUnchecked("EventTime", &startHour);
        iter.getValueUnchecked("EventTime2", &startMin);
        iter.getValueUnchecked("EventTime3", &endHour);
        iter.getValueUnchecked("EventTime4", &endMin);

        iter.getValueUnchecked("EventLoad", &data.mLoad);
        iter.getValueUnchecked("EventFlag", &data.mFlag);
        iter.getValueUnchecked("EventLock", &data.mLock);
        iter.getValueUnchecked("PlayerStop", &data.mPlayerStop);

        iter.getValueUnchecked("CharacterName", &name);

        iter.getValueUnchecked("disappear_flag", &data.mDisappearFlag);
        iter.getValueUnchecked("event_parameter", &data.mParameter);

        data.mCharacterIdx = Koga::EnTypesManager::getActorIndex(name);
        data.mStartTime = startHour * 60 + startMin;
        data.mEndTime = endHour * 60 + endMin;

        Event::add(&data);
    }
}

void ChandelierInfo::load() {
    Koga::ToolData* pObjInfo = Koga::GameModeUtil::getJmpResource("ObjInfo");
    if (pObjInfo == nullptr) {
        return;
    }

    ChandelierInfo records[MAX_OBJS];
    u32 chandlierRoomIDs[MAX_OBJS];
    u32 temp = 0, count = 0;

    for (u16 objNum = 0; objNum < pObjInfo->getDataEntryNum(); objNum++) {
        u16 rowNum = objNum;
        const char* name;
        pObjInfo->getValue(rowNum, "name", &name);
        if (!strcmp(name, "chandlier")) {
            pObjInfo->getValue(rowNum, "pos_x", &records[count].mPos.x);
            pObjInfo->getValue(rowNum, "pos_y", &records[count].mPos.y);
            pObjInfo->getValue(rowNum, "pos_z", &records[count].mPos.z);

            f32 scale;
            pObjInfo->getValue(rowNum, "scale_x", &scale);
            
            chandlierRoomIDs[count] = fn_80017ADC(records[count].mPos, temp); // Gets Room ID from position?
            temp = chandlierRoomIDs[count];
            count++;
        }
    }

    if (count == 0) {
        return;
    }

    // Requires some more decomp of other functions, but looks like it 
    // loops and assigns the rooms their Chandeliers
}

FurnitureInfo::FurnitureInfo() {
    mNumEntries = 0;
}

void FurnitureInfo::load() {
    Koga::ToolData* pRoomInfo = Koga::GameModeUtil::getJmpResource("FurnitureInfo");
    mData = pRoomInfo;
    if (pRoomInfo == nullptr) {
        mNumEntries = 0;
        return;
    }

    s32 numEntries = mData->getDataEntryNum();
    mNumEntries = numEntries;
    mPosXIdx = mData->searchItemInfo("pos_x");
    mPosYIdx = mData->searchItemInfo("pos_y");
    mPosZIdx = mData->searchItemInfo("pos_z");

    mDirXIdx = mData->searchItemInfo("dir_x");
    mDirYIdx = mData->searchItemInfo("dir_y");
    mDirZIdx = mData->searchItemInfo("dir_z");

    mDmdNameIdx = mData->searchItemInfo("dmd_name");
    mRoomNoIdx = mData->searchItemInfo("room_no");

    mFurnitureXIdx = mData->searchItemInfo("furniture_x");
    mFurnitureYIdx = mData->searchItemInfo("furniture_y");
    mFurnitureZIdx = mData->searchItemInfo("furniture_z");

    mMoveIdx = mData->searchItemInfo("move");
    mMoveLevelIdx = mData->searchItemInfo("move_level");
    mNotTransparentIdx = mData->searchItemInfo("not_transparent");

    mArg0Idx = mData->searchItemInfo("arg0");
    mArg1Idx = mData->searchItemInfo("arg1");
    mArg2Idx = mData->searchItemInfo("arg2");

    mGenerateIdx = mData->searchItemInfo("generate");
    mGenerateNumIdx = mData->searchItemInfo("generate_num");

    mAppearFlagIdx = mData->searchItemInfo("appear_flag");
    mDisappearFlagIdx = mData->searchItemInfo("disappear_flag");
    mFurnitureSoundIdx = mData->searchItemInfo("furniture_sound");

    mTelesaHideIdx = mData->searchItemInfo("telesa_hide");
    mTelesaAppearIdx = mData->searchItemInfo("telesa_appear");

    mItemTableIdx = mData->searchItemInfo("item_table");

    mSheetIdx = mData->searchItemInfo("sheet");
    mSheetGumIdx = mData->searchItemInfo("sheet_gum");
    mSheetTextureIdx = mData->searchItemInfo("sheet_texture");

    mCounterIdx = mData->searchItemInfo("counter");
    mAccessNameIdx = mData->searchItemInfo("access_name");
    mItemOffsetYIdx = mData->searchItemInfo("item_offset_y");
}

u8 FurnitureInfo::getActiveFurniture(u8 roomNo, u16* pOut) {
    u16* pDst = pOut;
    u32 room = roomNo;
    s32 count = 0;
    for (u16 i = 0; i < mNumEntries; i++) {
        if (room != getFurnitureValue(i, mRoomNoIdx)) {
            continue;
        }

        u32 appearFlag = getFurnitureValue(i, mAppearFlagIdx);
        u32 disappearFlag = getFurnitureValue(i, mDisappearFlagIdx);
        if (isActive(appearFlag, disappearFlag) == 1) { 
            *pDst++ = i;
            count++;
        }
    }

    return count;
}

void FurnitureInfo::getDmdName(u16 entryIndex, char* out) {
    strcpy(out, mData->getStringValue(entryIndex, mDmdNameIdx));
}

void FurnitureInfo::loadEntry(u16 entryNum) {
    s32 entry = entryNum;
    mPos.x = mData->getRawValue<f32>(entry, mPosXIdx);
    mPos.y = mData->getRawValue<f32>(entry, mPosYIdx);
    mPos.z = mData->getRawValue<f32>(entry, mPosZIdx);

    mDir.x = mData->getRawValue<f32>(entry, mDirXIdx);
    mDir.y = mData->getRawValue<f32>(entry, mDirYIdx);
    mDir.z = mData->getRawValue<f32>(entry, mDirZIdx);

    mFurnitureX = getFurnitureValue(entry, mFurnitureXIdx);
    mFurnitureY = getFurnitureValue(entry, mFurnitureYIdx);
    mFurnitureZ = getFurnitureValue(entry, mFurnitureZIdx);

    mMove = getFurnitureValue(entry, mMoveIdx);
    mMoveLvl = getFurnitureValue(entry, mMoveLevelIdx);
    mNotTransparent = getFurnitureValue(entry, mNotTransparentIdx);

    mArg0 = mData->getRawValue<f32>(entry, mArg0Idx);
    mArg1 = mData->getRawValueByEntry<f32>(entry, mArg1Idx);
    mArg2 = mData->getRawValue<f32>(entry, mArg2Idx);

    mGenerate = getFurnitureValue(entry, mGenerateIdx);
    mGenerateNum = getFurnitureValue(entry, mGenerateNumIdx);

    mAppearFlag = getFurnitureValue(entry, mAppearFlagIdx);
    mDisappearFlag = getFurnitureValue(entry, mDisappearFlagIdx);

    mFurnitureSound = getFurnitureValue(entry, mFurnitureSoundIdx);

    mTelesaHide = getFurnitureValue(entry, mTelesaHideIdx);
    mTelesaAppear = getFurnitureValue(entry, mTelesaAppearIdx);

    mRoomNo = getFurnitureValue(entry, mRoomNoIdx);

    mItemTable = getFurnitureValue(entry, mItemTableIdx);

    mSheet = getFurnitureValue(entry, mSheetIdx);
    mSheetGum = mData->getBoolValue(entry, mSheetGumIdx);
    mSheetTexture = getFurnitureValue(entry, mSheetTextureIdx);

    mCounter = getFurnitureValue(entry, mCounterIdx);

    mAccessName = mData->getStringValue(entry, mAccessNameIdx);

    mItemOffsetY = mData->getRawValue<f32>(entry, mItemOffsetYIdx);
}

void FurnitureInfo::init() {
    gFurnitureInfo.load();
}

s8 RoomInfo::getDustLv(u8 idx) {
    if (gRoomInfo.mRoomNoRowIdx[idx] == -1) {
        return 0;
    }

    return gRoomInfo.getRoomValue(gRoomInfo.mRoomNoRowIdx[idx], gRoomInfo.mDustLvIdx);
}
