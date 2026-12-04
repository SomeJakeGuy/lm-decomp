#include <string.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Unsorted/8002D4D0.hpp"
#include "System/Scenes/MainGameScene.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Unsorted/Event.hpp"
#include "Unsorted/Room.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/ToolData.hpp"
#include "macros.h"

#define MAX_OBJS 150

dummy_float_data()
enemies_float_data()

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

    for (s32 i = 0; i < mData->getJMapData()->mNumEntries; i++) {
        u16 idx = i;
        u32 room = mData->getUnsignedValue<u32>(idx, mRoomNoIdx);
        mRoomNoRowIdx[room] = i;
        if (mData->getExpectedUnsignedValue(idx, mDustLvIdx)) {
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
    EventInfo data;
    Koga::ToolData* pEventInfo = Koga::GameModeUtil::getJmpResource("EventInfo");

    if (pEventInfo == nullptr) {
        Event::init(0);
        return;
    }

    Event::init(pEventInfo->getJMapData()->mNumEntries);
    for (s32 eventNums = 0; eventNums < pEventInfo->getJMapData()->mNumEntries; eventNums++) {
        u16 currNum = eventNums;
        u32 startHour = 0, startMin = 0, endHour = 0, endMin = 0;
        const char* name;

        pEventInfo->getValue(currNum, "pos_x", &data.mPos.x);
        pEventInfo->getValue(currNum, "pos_y", &data.mPos.y);
        pEventInfo->getValue(currNum, "pos_z", &data.mPos.z);
        
        pEventInfo->getValue(currNum, "EventNo", &data.mNum);
        pEventInfo->getValue(currNum, "EventIf", &data.mIfType);
        pEventInfo->getValue(currNum, "EventArea", &data.mArea);

        pEventInfo->getValue(currNum, "EventTime", &startHour);
        pEventInfo->getValue(currNum, "EventTime2", &startMin);
        pEventInfo->getValue(currNum, "EventTime3", &endHour);
        pEventInfo->getValue(currNum, "EventTime4", &endMin);

        pEventInfo->getValue(currNum, "EventLoad", &data.mLoad);
        pEventInfo->getValue(currNum, "EventFlag", &data.mFlag);
        pEventInfo->getValue(currNum, "EventLock", &data.mLock);
        pEventInfo->getValue(currNum, "PlayerStop", &data.mPlayerStop);

        pEventInfo->getValue(currNum, "CharacterName", &name);

        pEventInfo->getValue(currNum, "disappear_flag", &data.mDisappearFlag);
        pEventInfo->getValue(currNum, "event_parameter", &data.mParameter);

        data.mCharacterIdx = Koga::EnTypesManager::getActorIndex(name);
        data.mStartTime = startHour * 60 + startMin;
        data.mEndTime = endHour * 60 + endMin;

        Event::add(&data);
    }
}

void RoomInfo::loadChandeliers() {
    Koga::ToolData* pObjInfo = Koga::GameModeUtil::getJmpResource("ObjInfo");
    if (pObjInfo == nullptr) {
        return;
    }

    ChandelierInfo records[MAX_OBJS];
    u32 chandlierRoomIDs[MAX_OBJS];
    u32 temp = 0, count = 0;

    for (u16 objNum = 0; objNum < pObjInfo->getJMapData()->mNumEntries; objNum++) {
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
