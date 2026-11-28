#include "Unsorted/8002D4D0.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Unsorted/8002B4B8.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/ToolData.hpp"
#include "macros.h"

dummy_float_data()
enemies_float_data()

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

void EventInfo::loadEventInfo() {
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

        Event::fn_8002BD00(&data);
    }
}
