#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <stdio.h>

#include "Unsorted/Event.hpp"
#include "Unsorted/MoveObj.hpp"
#include "Unsorted/Player.hpp"
#include "System/Scenes/SceneManager.hpp"
#include "Unsorted/MapInfo.hpp"
#include "Koga/800E9568.hpp"
#include "System/DiscFile.hpp"
#include "Unsorted/GBHClock.hpp"
#include "System/Scenes/SceneFunctionCalls.hpp"
#include "Unsorted/EventScript.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Unsorted/PlayerInteraction.hpp"
#include "macros.h"

dummy_float_data()
enemies_float_data()

static char sKopaName[] = "dkopabody";

Event* gEvents;
static s16 sEventCount;
static Event* sCurrentEvent;
s8 gEventFlags[MAX_EVENTS];

static u8 sEventNoInterrupt;
static u8 sEventDebugStop;

// Per-Event Functions Declarations
static void fn_8002CB84();
static void fn_8002CBA4();
static void fn_8002CBC4();
static void fn_8002CBC8();
static void fn_8002CBCC();
static void fn_8002CBEC();
static void fn_8002CBF0();
static void fn_8002CC14();
static void fn_8002CC38();
static void fn_8002CC58();
static void fn_8002CC5C();
static void fn_8002CC7C();
static void fn_8002CC80();
static void fn_8002CC84();
static void fn_8002CC88();
static void fn_8002CC8C();
static void fn_8002CCD8();
static void fn_8002CD14();
static void fn_8002CD48();
static void fn_8002CDB8();
static void fn_8002CEB0();
static void fn_8002CEFC();
static void fn_8002CF00();
static void fn_8002CF04();
static void fn_8002CF08();
static void fn_8002CF0C();
static void fn_8002CF10();
static void fn_8002CF14();
static void fn_8002CF18();
static void fn_8002CF1C();
static void fn_8002CF20();
static void fn_8002CF24();
static void fn_8002CF28();
static void fn_8002CF2C();
static void fn_8002CF30();
static void fn_8002CF34();
static void fn_8002CF38();
static void fn_8002CF3C();
static void fn_8002CF40();
static void fn_8002CF44();
static void fn_8002CF48();
static void fn_8002CF4C();
static void fn_8002CF50();
static void fn_8002CF54();
static void fn_8002CF58();
static void fn_8002CF5C();
static void fn_8002CF60();
static void fn_8002CF64();
static void fn_8002CF68();
static void fn_8002CF6C();
static void fn_8002CF70();
static void fn_8002CF74();
static void fn_8002CF78();
static void fn_8002CF7C();
static void fn_8002CF80();
static void fn_8002CF84();
static void fn_8002CF88();
static void fn_8002CF8C();
static void fn_8002CF90();
static void fn_8002CF94();
static void fn_8002CF98();
static void fn_8002CF9C();
static void fn_8002CFA0();
static void fn_8002CFA4();
static void fn_8002CFA8();
static void fn_8002CFAC();
static void fn_8002CFB0();
static void fn_8002CFB4();
static void fn_8002CFB8();
static void fn_8002CFBC();
static void fn_8002CFC0();
static void fn_8002CFC4();
static void fn_8002CFC8();
static void fn_8002CFCC();
static void fn_8002CFD0();
static void fn_8002CFD4();
static void fn_8002CFF4();
static void fn_8002CFF8();
static void fn_8002CFFC();
static void fn_8002D000();
static void fn_8002D004();
static void fn_8002D008();
static void fn_8002D00C();
static void fn_8002D010();
static void fn_8002D014();
static void fn_8002D018();
static void fn_8002D01C();
static void fn_8002D020();
static void fn_8002D024();
static void fn_8002D028();
static void fn_8002D02C();
static void fn_8002D030();
static void fn_8002D034();
static void fn_8002D038();
static void fn_8002D03C();
static void fn_8002D040();
static void fn_8002D044();
static void fn_8002D048();
static void fn_8002D04C();
static void fn_8002D050();
static void fn_8002D054();
static void fn_8002D058();
static void fn_8002D05C();
static void fn_8002D060();
static void fn_8002D064();
static void fn_8002D068();
static void fn_8002D06C();
static void fn_8002D08C();
static void fn_8002D090();
static void fn_8002D094();
static void fn_8002D098();
static void fn_8002D09C();
static void fn_8002D0A0();
static void fn_8002D0A4();
static void fn_8002D0A8();
static void fn_8002D0AC();
static void fn_8002D0B0();
static void fn_8002D0B4();
static void fn_8002D0B8();
static void fn_8002D0BC();
static void fn_8002D0C0();
static void fn_8002D0C4();
static void fn_8002D0C8();
static void fn_8002D0CC();
static void fn_8002D0D0();
static void fn_8002D0D4();
static void fn_8002D0D8();
static void fn_8002D0DC();
static void fn_8002D0E0();
static void fn_8002D0E4();
static void fn_8002D0E8();
static void fn_8002D0EC();
static void fn_8002D0F0();
static void fn_8002D0F4();
static void fn_8002D0F8();
static void fn_8002D0FC();
static void fn_8002D100();
static void fn_8002D104();
static void fn_8002D108();
static void fn_8002D10C();
static void fn_8002D110();
static void fn_8002D114();
static void fn_8002D118();
static void fn_8002D11C();
static void fn_8002D120();
static void fn_8002D124();
static void fn_8002D128();
static void fn_8002D12C();
static void fn_8002D130();
static void fn_8002D134();
static void fn_8002D138();
static void fn_8002D13C();
static void fn_8002D140();
static void fn_8002D144();
static void fn_8002D148();
static void fn_8002D14C();
static void fn_8002D150();
static void fn_8002D174();
static void fn_8002D198();
static void fn_8002D1B8();
static void fn_8002D1BC();
static void fn_8002D1C0();
static void fn_8002D1C4();
static void fn_8002D1C8();
static void fn_8002D1CC();
static void fn_8002D1D0();
static void fn_8002D1D4();
static void fn_8002D1D8();
static void fn_8002D1DC();
static void fn_8002D1E0();
static void fn_8002D1E4();
static void fn_8002D1E8();
static void fn_8002D1EC();
static void fn_8002D1F0();
static void fn_8002D1F4();
static void fn_8002D1F8();
static void fn_8002D1FC();
static void fn_8002D200();
static void fn_8002D204();
static void fn_8002D208();
static void fn_8002D20C();
static void fn_8002D210();
static void fn_8002D214();
static void fn_8002D218();
static void fn_8002D21C();
static void fn_8002D220();
static void fn_8002D224();
static void fn_8002D228();
static void fn_8002D22C();
static void fn_8002D230();
static void fn_8002D234();
static void fn_8002D238();
static void fn_8002D23C();
static void fn_8002D240();
static void fn_8002D244();
static void fn_8002D274();
static void fn_8002D278();
static void fn_8002D27C();
static void fn_8002D280();
static void fn_8002D284();
static void fn_8002D288();
static void fn_8002D28C();
static void fn_8002D290();
static void fn_8002D294();
static void fn_8002D298();
static void fn_8002D29C();
static void fn_8002D2A0();
static void fn_8002D2C0();
static void fn_8002D2C4();
static void fn_8002D2C8();
static void fn_8002D2CC();
static void fn_8002D2D0();
static void fn_8002D2D4();
static void fn_8002D2D8();
static void fn_8002D2DC();
static void fn_8002D2E0();
static void fn_8002D2E4();
static void fn_8002D2E8();
static void fn_8002D2EC();
static void fn_8002D2F0();
static void fn_8002D2F4();
static void fn_8002D2F8();
static void fn_8002D2FC();
static void fn_8002D300();
static void fn_8002D304();
static void fn_8002D308();
static void fn_8002D30C();
static void fn_8002D310();
static void fn_8002D344();
static void fn_8002D348();
static void fn_8002D34C();
static void fn_8002D350();
static void fn_8002D354();
static void fn_8002D358();
static void fn_8002D35C();
static void fn_8002D360();
static void fn_8002D364();
static void fn_8002D368();
static void fn_8002D36C();
static void fn_8002D370();
static void fn_8002D374();
static void fn_8002D378();
static void fn_8002D37C();
static void fn_8002D380();
static void fn_8002D384();
static void fn_8002D388();
static void fn_8002D38C();
static void fn_8002D390();
static void fn_8002D394();
static void fn_8002D398();
static void fn_8002D39C();
static void fn_8002D3A0();
static void fn_8002D3A4();
static void fn_8002D3A8();
static void fn_8002D3AC();
static void fn_8002D3B0();
static void fn_8002D3B4();
static void fn_8002D3B8();
static void fn_8002D3BC();
static void fn_8002D3C0();
static void fn_8002D3C4();
static void fn_8002D3C8();
static void fn_8002D3CC();
static void fn_8002D3D0();
static void fn_8002D3D4();
static void fn_8002D3D8();
static void fn_8002D3DC();
static void fn_8002D3E0();
static void fn_8002D3E4();
static void fn_8002D3E8();
static void fn_8002D3EC();
static void fn_8002D3F0();
static void fn_8002D3F4();
static void fn_8002D3F8();
static void fn_8002D3FC();
static void fn_8002D400();
static void fn_8002D404();
static void fn_8002D408();
static void fn_8002D40C();
static void fn_8002D410();
static void fn_8002D414();
static void fn_8002D418();
static void fn_8002D41C();
static void fn_8002D420();
static void fn_8002D424();
static void fn_8002D428();
static void fn_8002D42C();
static void fn_8002D430();
static void fn_8002D434();
static void fn_8002D438();
static void fn_8002D43C();
static void fn_8002D440();
static void fn_8002D444();
static void fn_8002D448();
static void fn_8002D44C();
static void fn_8002D450();
static void fn_8002D454();
static void fn_8002D458();
static void fn_8002D45C();
static void fn_8002D460();
static void fn_8002D464();
static void fn_8002D468();
static void fn_8002D46C();
static void fn_8002D470();
static void fn_8002D474();
static void fn_8002D478();
static void fn_8002D47C();
static void fn_8002D480();
static void fn_8002D484();
static void fn_8002D488();
static void fn_8002D48C();
static void fn_8002D490();
static void fn_8002D494();
static void fn_8002D498();
static void fn_8002D49C();
static void fn_8002D4A0();
static void fn_8002D4A4();
static void fn_8002D4A8();
static void fn_8002D4AC();
static void fn_8002D4B0();
static void fn_8002D4B4();
static void fn_8002D4B8();
static void fn_8002D4BC();
static void fn_8002D4C0();
static void fn_8002D4C4();
static void fn_8002D4C8();
static void fn_8002D4CC();

static EventFunc sEventFuncs[3][MAX_EVENTS] = {
    {
        fn_8002CB84, fn_8002CBC8, fn_8002CBF0, fn_8002CC58,
        fn_8002CC80, fn_8002CC8C, fn_8002CD48, fn_8002CEFC,
        fn_8002CF08, fn_8002CF14, fn_8002CF20, fn_8002CF2C,
        fn_8002CF38, fn_8002CF44, fn_8002CF50, fn_8002CF5C,
        fn_8002CF68, fn_8002CF74, fn_8002CF80, fn_8002CF8C,
        fn_8002CF98, fn_8002CFA4, fn_8002CFB0, fn_8002CFBC,
        fn_8002CFC8, fn_8002CFD4, fn_8002CFFC, fn_8002D008,
        fn_8002D014, fn_8002D020, fn_8002D02C, fn_8002D038,
        fn_8002D044, fn_8002D050, fn_8002D05C, fn_8002D068,
        fn_8002D090, fn_8002D09C, fn_8002D0A8, fn_8002D0B4,
        fn_8002D0C0, fn_8002D0CC, fn_8002D0D8, fn_8002D0E4,
        fn_8002D0F0, fn_8002D0FC, fn_8002D108, fn_8002D114,
        fn_8002D120, fn_8002D12C, fn_8002D138, fn_8002D144,
        fn_8002D150, fn_8002D1B8, fn_8002D1C4, fn_8002D1D0,
        fn_8002D1DC, fn_8002D1E8, fn_8002D1F4, fn_8002D200,
        fn_8002D20C, fn_8002D218, fn_8002D224, fn_8002D230,
        fn_8002D23C, fn_8002D274, fn_8002D280, fn_8002D28C,
        fn_8002D298, fn_8002D2C0, fn_8002D2CC, fn_8002D2D8,
        fn_8002D2E4, fn_8002D2F0, fn_8002D2FC, fn_8002D308,
        fn_8002D344, fn_8002D350, fn_8002D35C, fn_8002D368,
        fn_8002D374, fn_8002D380, fn_8002D38C, fn_8002D398,
        fn_8002D3A4, fn_8002D3B0, fn_8002D3BC, fn_8002D3C8,
        fn_8002D3D4, fn_8002D3E0, fn_8002D3EC, fn_8002D3F8,
        fn_8002D404, fn_8002D410, fn_8002D41C, fn_8002D428,
        fn_8002D434, fn_8002D440, fn_8002D44C, fn_8002D458,
        fn_8002D464, fn_8002D470, fn_8002D47C, fn_8002D488,
        fn_8002D494, fn_8002D4A0, fn_8002D4AC, fn_8002D4B8,
        fn_8002D4C4,
    },
    {
    fn_8002CBA4, fn_8002CBCC, fn_8002CC14, fn_8002CC5C,
    fn_8002CC84, fn_8002CCD8, fn_8002CDB8, fn_8002CF00,
    fn_8002CF0C, fn_8002CF18, fn_8002CF24, fn_8002CF30,
    fn_8002CF3C, fn_8002CF48, fn_8002CF54, fn_8002CF60,
    fn_8002CF6C, fn_8002CF78, fn_8002CF84, fn_8002CF90,
    fn_8002CF9C,fn_8002CFA8, fn_8002CFB4, fn_8002CFC0,
    fn_8002CFCC, fn_8002CFF4, fn_8002D000, fn_8002D00C,
    fn_8002D018, fn_8002D024, fn_8002D030, fn_8002D03C,
    fn_8002D048, fn_8002D054, fn_8002D060, fn_8002D06C,
    fn_8002D094, fn_8002D0A0, fn_8002D0AC, fn_8002D0B8,
    fn_8002D0C4, fn_8002D0D0, fn_8002D0DC, fn_8002D0E8,
    fn_8002D0F4, fn_8002D100, fn_8002D10C, fn_8002D118,
    fn_8002D124, fn_8002D130, fn_8002D13C, fn_8002D148,
    fn_8002D174, fn_8002D1BC, fn_8002D1C8, fn_8002D1D4,
    fn_8002D1E0, fn_8002D1EC, fn_8002D1F8, fn_8002D204,
    fn_8002D210, fn_8002D21C, fn_8002D228, fn_8002D234,
    fn_8002D240, fn_8002D278, fn_8002D284, fn_8002D290,
    fn_8002D29C, fn_8002D2C4, fn_8002D2D0, fn_8002D2DC,
    fn_8002D2E8, fn_8002D2F4, fn_8002D300, fn_8002D30C,
    fn_8002D348, fn_8002D354, fn_8002D360, fn_8002D36C,
    fn_8002D378, fn_8002D384, fn_8002D390, fn_8002D39C,
    fn_8002D3A8, fn_8002D3B4, fn_8002D3C0, fn_8002D3CC,
    fn_8002D3D8, fn_8002D3E4, fn_8002D3F0, fn_8002D3FC,
    fn_8002D408, fn_8002D414, fn_8002D420, fn_8002D42C,
    fn_8002D438, fn_8002D444, fn_8002D450, fn_8002D45C,
    fn_8002D468, fn_8002D474, fn_8002D480, fn_8002D48C,
    fn_8002D498, fn_8002D4A4, fn_8002D4B0, fn_8002D4BC,
    fn_8002D4C8,
    },
    {
    fn_8002CBC4, fn_8002CBEC, fn_8002CC38, fn_8002CC7C,
    fn_8002CC88, fn_8002CD14, fn_8002CEB0, fn_8002CF04,
    fn_8002CF10, fn_8002CF1C, fn_8002CF28, fn_8002CF34,
    fn_8002CF40, fn_8002CF4C, fn_8002CF58, fn_8002CF64,
    fn_8002CF70, fn_8002CF7C, fn_8002CF88, fn_8002CF94,
    fn_8002CFA0, fn_8002CFAC, fn_8002CFB8, fn_8002CFC4,
    fn_8002CFD0, fn_8002CFF8, fn_8002D004, fn_8002D010,
    fn_8002D01C, fn_8002D028, fn_8002D034, fn_8002D040,
    fn_8002D04C, fn_8002D058, fn_8002D064, fn_8002D08C,
    fn_8002D098, fn_8002D0A4, fn_8002D0B0, fn_8002D0BC,
    fn_8002D0C8, fn_8002D0D4, fn_8002D0E0, fn_8002D0EC,
    fn_8002D0F8, fn_8002D104, fn_8002D110, fn_8002D11C,
    fn_8002D128, fn_8002D134, fn_8002D140, fn_8002D14C,
    fn_8002D198, fn_8002D1C0, fn_8002D1CC, fn_8002D1D8,
    fn_8002D1E4, fn_8002D1F0, fn_8002D1FC, fn_8002D208,
    fn_8002D214, fn_8002D220, fn_8002D22C, fn_8002D238,
    fn_8002D244, fn_8002D27C, fn_8002D288, fn_8002D294,
    fn_8002D2A0, fn_8002D2C8, fn_8002D2D4, fn_8002D2E0,
    fn_8002D2EC, fn_8002D2F8, fn_8002D304, fn_8002D310,
    fn_8002D34C, fn_8002D358, fn_8002D364, fn_8002D370,
    fn_8002D37C, fn_8002D388, fn_8002D394, fn_8002D3A0,
    fn_8002D3AC, fn_8002D3B8, fn_8002D3C4, fn_8002D3D0,
    fn_8002D3DC, fn_8002D3E8, fn_8002D3F4, fn_8002D400,
    fn_8002D40C, fn_8002D418, fn_8002D424, fn_8002D430,
    fn_8002D43C, fn_8002D448, fn_8002D454, fn_8002D460,
    fn_8002D46C, fn_8002D478, fn_8002D484, fn_8002D490,
    fn_8002D49C, fn_8002D4A8, fn_8002D4B4, fn_8002D4C0,
    fn_8002D4CC,
    }
};


s32 Event::getEventFlags(s16 eventNum) {
    if (eventNum > MAX_EVENTS) {
        return 0;
    }

    return gEventFlags[eventNum];
}

s8 Event::checkTimeRange(s32 lower, s32 upper) {
    s32 currentTimeInSeconds = sGBHClockMinutes + sGBHClockHours * 60;

    if (currentTimeInSeconds >= lower && currentTimeInSeconds < upper) {
        return 1;
    }
    
    if (currentTimeInSeconds >= upper) {
        return 2;
    }

    return 0;
}

Event::Event() {
    mFlags = 0;
    mArchiveBuffer = nullptr;
}

void Event::updateData(EventInfo* pEventInfo) {
    mLoad = pEventInfo->mLoad;
    mTriggerFlag = pEventInfo->mFlag;
    mDisappearFlag = pEventInfo->mDisappearFlag;
    mStartTime = static_cast<s16>(pEventInfo->mStartTime);
    mEndTime = static_cast<s16>(pEventInfo->mEndTime);
    mCharacterIdx = pEventInfo->mCharacterIdx;
    mParameter = pEventInfo->mParameter;

    if (mStartTime != 0 || mEndTime != 0) {
        mFlags |= EVENT_REQUIRES_TIME;
    }

    if (pEventInfo->mLoad == 0) {
        mFlags |= EVENT_NO_LIMIT;
    } else if (lbl_803CDEB0[pEventInfo->mNum] >= mLoad) { // Something else funky is going on here, but need lbl_803CDEB0 further decomp
        mFlags |= EVENT_DISABLED;
    }

    if (EventScript::checkFlag(mDisappearFlag)) {
        mFlags |= EVENT_DISABLED;
    }

    if (pEventInfo->mLock == 1) {
        mFlags |= EVENT_NO_INTERRUPT;
    }

    if (pEventInfo->mPlayerStop == 1) {
        mFlags |= EVENT_FREEZE_PLAYER;
    }

    if (!(mFlags & EVENT_NOT_ENABLED) && mTriggerFlag == 0) {
        gEventFlags[mNum] = 1;
    }
}

void Event::onEventArchiveLoad(void*, DiscFileInfo* pInfo) {
    Event* event = static_cast<Event*>(getDiscFileCallbackArg(pInfo));
    event->mFlags |= Event::EVENT_ARCHIVE_LOADED;
}

s8 Event::canStart() {
    FORCE_DONT_INLINE;
    if (mTriggerFlag != 0 && EventScript::checkFlag(mTriggerFlag) == 0) {
        return 0;
    }

    if (mDisappearFlag != 0 && EventScript::checkFlag(mDisappearFlag) != 0) {
        return 0;
    }

    if (sEventNoInterrupt != 0) {
        return 0;
    }

    // Requires full decompilation of the return fn_800AD39C, as this checks 0x94
    if (fn_800AD39C(0) && (mNum == 30 || mNum == 40 || mNum == 84)) {
        return 0;
    }
    
    // Requires full decompilation of the return fn_800AD39C, as this checks 0x48
    if (fn_800AD39C(0)) {
        return 0;
    }

    return mStartCheck(this);
}

void Event::update() {
    if (mFlags & EVENT_DISABLED) {
        return;
    }

    if (!(mFlags & EVENT_START_BLOCKED) && sEventDebugStop == 0 && 
        canStart() == 1 && checkEventTime(0) == 1) {
            if (mFlags & EVENT_FREEZE_PLAYER) {
                PlayerInteractionInfo sPlayer;
                sPlayer.mStopFrames = 30;
                sendPlayerInteraction(0, INTERACTION_EVENT_PLAYER_STOP, &sPlayer);
            }

            if (mFlags & EVENT_NO_INTERRUPT) {
                sEventNoInterrupt++;
            }

            mFlags |= EVENT_RUNNING; 
            mFrameCount = 0;

            char eventPath[128];
            sprintf(eventPath, "/Event/event%02d.szp", mNum);
            mArchiveBuffer = openCompressedArchiveAsync(eventPath, onEventArchiveLoad, nullptr, this);

            if (mArchiveBuffer == nullptr) {
                mFlags |= EVENT_ARCHIVE_LOADED;
            }
    }

    if (getEventFlags(mNum) == 0 && mTriggerFlag != 0 && 
        EventScript::checkFlag(mTriggerFlag) == 1 && 
        checkEventTime(1) == 1 ) {
            gEventFlags[mNum] = 1;
    }

    if (mFlags & EVENT_NEEDS_RESET && !(mFlags & EVENT_RUNNING)) {
        if (mResetCheck(this) == 1) {
            mFlags &= ~EVENT_NEEDS_RESET;
        }
    }

    if (!(mFlags & EVENT_ARCHIVE_LOADED)) {
        return;
    }

    if (mFrameCount == 0) {
        EventFunc startFunc = mOnStart;
        EventScript::loadScript(getCurrentEventArchiveBuffer());
        fn_800F3D2C();
        startFunc();
    } else {
        EventFunc updateFunc = mOnUpdate;
        fn_800F3F9C();
        if (EventScript::update() != 0) {
            setScriptDone();
            fn_800F3D2C();
        }

        updateFunc();
        mFlags |= 0x20;
    }

    mFrameCount++;

    if (!(mFlags & 0x2) && mEndCheck(this) != 1) {
        fn_800AD39C(0);
    }

    end();
}

void Event::end() {
    EventFunc endFunc = mOnEnd;
    SceneManager::sSceneChangePending = 0;
    fn_8002456C();
    fn_800F3D2C();
    fn_80043E04();
    EventScript::fn_80065DA4();
    if (EventScript::fn_80066D74() == 0) {
        Player* pPlayer = getPlayer(0);
        pPlayer->mFlags &= ~MoveObj::FLAG_NO_SHADOW;
    }

    EventScript::setFlagOff(94);
    endFunc();

    if (mArchiveBuffer != nullptr) {
        mArchiveBuffer->unmount();
    }

    mArchiveBuffer = 0;
    mFlags &= ~EVENT_RUN_STATE;
    mFlags &= ~EVENT_LOAD_STATE;
    gEventFlags[mNum] = 0;
    
    if (mFlags & EVENT_NO_INTERRUPT) {
        sEventNoInterrupt--;
    }

    mFlags |= EVENT_NEEDS_RESET;

    if (!(mFlags & EVENT_NO_LIMIT)) {
        // Need lbl_803CDEB0 further decomp
        lbl_803CDEB0[mNum] += 1;
    }

    if (!(mFlags & EVENT_NO_LIMIT)) {
        // Need lbl_803CDEB0 further decomp
        lbl_803CDEB0[mNum] += 1;
    }

    if (EventScript::checkFlag(mDisappearFlag)) {
        mFlags |= EVENT_DISABLED;
    }
 }

s8 Event::checkEventTime(s32 margin) {
    if (!(mFlags & EVENT_REQUIRES_TIME)) {
        return 1;
    }

    return checkTimeRange(mStartTime - margin, mEndTime);
}

void Event::init(s32 count) {
    sEventCount = 0;
    sEventNoInterrupt = 0;

    for (int eventNum = 0; eventNum < MAX_EVENTS; eventNum++) {
        gEventFlags[eventNum] = 0;
    }

    if (count != 0) {
        gEvents = new Event[count];
    }
}

void Event::add(EventInfo* pEventInfo) {
    EventCheckFunc startCheck;
    EventCheckFunc endCheck;
    EventCheckFunc resetCheck;

    switch (pEventInfo->mIfType) {
        case 0:
            startCheck = fn_8002C9E0;
            endCheck = fn_8002CB20;
            resetCheck = fn_8002C9E0;
            break;
        case 1:
            startCheck = fn_8002C364;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E0;
            break;
        case 2:
            startCheck = fn_8002C8B4;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E8;
            break;
        case 3:
            startCheck = fn_8002C590;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E8;
            break;
        case 4:
            startCheck = fn_8002C250;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E8;
            break;
        case 5:
            startCheck = fn_8002C690;
            endCheck = fn_8002CA34;
            resetCheck = fn_8002CA34;
            break;
        case 6:
            startCheck = fn_8002C798;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E8;
            break;
        default:
            startCheck = fn_8002C250;
            endCheck = fn_8002C9E8;
            resetCheck = fn_8002C9E8;
            break;
    }
    f32 area = pEventInfo->mArea;
    JGeometry::TVec3f pos = pEventInfo->mPos;
    Event* currEvent = &gEvents[sEventCount];
    s16 num = pEventInfo->mNum;
    
    currEvent->mNum = num;
    currEvent->mPos.set(pos);
    currEvent->mRoomInfo = fn_80017ADC(currEvent->mPos, -1);
    currEvent->mStartCheck = startCheck;
    currEvent->mEndCheck = endCheck;
    currEvent->mResetCheck = resetCheck;
    currEvent->mArea = area;
    currEvent->mOnStart = sEventFuncs[0][num];
    currEvent->mOnUpdate = sEventFuncs[1][num];
    currEvent->mOnEnd = sEventFuncs[2][num];

    gEvents[sEventCount].updateData(pEventInfo);
    sEventCount++;
}

void Event::reset() {}

s32 Event::getFrameCount() {
    return sCurrentEvent->mFrameCount;
}

void Event::setScriptDone() {
    sCurrentEvent->mFlags |= EVENT_SCRIPT_DONE;
}

s16 Event::getCurrentEventNum() {
    return sCurrentEvent->mNum;
}

u32 Event::getCurrentEventParameter() {
    return sCurrentEvent->mParameter;
}

Vec Event::getCurrentEventPosition() {
    return sCurrentEvent->getPosition();
}

JKRMemArchive* Event::getCurrentEventArchiveBuffer() {
    return sCurrentEvent->mArchiveBuffer;
}

void Event::updateAll() {
    for (s16 i = 0; i < sEventCount; i++) {
        sCurrentEvent = &gEvents[i];
        sCurrentEvent->update();
    }
}

void Event::destroy() {
    if (sEventCount == 0) {
        return;
    }

    for (s16 i = 0; i < sEventCount; i++) {
        sCurrentEvent = &gEvents[i];
        Event* event = sCurrentEvent;
        if (!(event->mFlags & 0x20)) {
            continue;
        }

        EventFunc endFunc = event->mOnEnd;
        fn_8002CB28();
        endFunc();

        if (event->mArchiveBuffer != nullptr) {
            event->mArchiveBuffer->unmount();
        }

        event->mArchiveBuffer = nullptr;
        event->mFlags &= ~EVENT_RUN_STATE;
        event->mFlags &= ~EVENT_LOAD_STATE;
        gEventFlags[event->mNum] += 0x30;
        
        if (event->mFlags & EVENT_NO_INTERRUPT) {
            sEventNoInterrupt--;
        }

        event->mFlags |= EVENT_NEEDS_RESET;
        if (!(event->mFlags & EVENT_NO_LIMIT)) { 
            // Need lbl_803CDEB0 further decomp
            event->mFlags |= 0x40; // Fake line just for path to be shown
        }

        if (event->mFlags & EVENT_NO_LIMIT && event->mLoad) { 
            // Need lbl_803CDEB0 further decomp
            event->mFlags |= EVENT_DISABLED;
        }

        if (EventScript::checkFlag(event->mDisappearFlag)) {
            event->mFlags |= EVENT_DISABLED;
        }
    }

    delete [] gEvents;
}

s8 Event::fn_8002C9E0(Event*) {
    return 1;
}

s8 Event::fn_8002CB20(Event*) {
    return 0;
}

s8 Event::fn_8002CB28() {
    SceneManager::sSceneChangePending = 0;
    fn_8002456C();
    fn_800F3D2C();
    fn_80043E04();
    EventScript::fn_80065DA4();
    if (EventScript::fn_80066D74() == 0) {
        Player* pPlayer = getPlayer(0);
        pPlayer->mFlags &= ~MoveObj::FLAG_NO_SHADOW;
    }

    EventScript::setFlagOff(94);
}


// And so... beings the per-Event functions...

void fn_8002CB84() {
    Event::getCurrentEventArchiveBuffer();
}

void fn_8002CBA4() {
    Event::getFrameCount();
}

void fn_8002CBC4() {}
void fn_8002CBC8() {}

void fn_8002CBCC() {
    Event::getFrameCount();
}

void fn_8002CBEC() {}

void fn_8002CBF0() {
    Event::getCurrentEventArchiveBuffer();
    fn_80121C38();
}

void fn_8002CC14() {
    Event::getFrameCount();
    fn_80122654();
}

void fn_8002CC38() {
    fn_80121CD0();
}

void fn_8002CC58() {}

void fn_8002CC5C() {
    Event::getFrameCount();
}

void fn_8002CC7C() {}
void fn_8002CC80() {}
void fn_8002CC84() {}
void fn_8002CC88() {}

// Requires some other struct to be decompiled
void fn_8002CC8C();
void fn_8002CCD8();
void fn_8002CD14();
void fn_8002CD48();
void fn_8002CDB8();
void fn_8002CEB0();

void fn_8002CEFC() {}
void fn_8002CF00() {}
void fn_8002CF04() {}
void fn_8002CF08() {}
void fn_8002CF0C() {}
void fn_8002CF10() {}
void fn_8002CF14() {}
void fn_8002CF18() {}
void fn_8002CF1C() {}
void fn_8002CF20() {}
void fn_8002CF24() {}
void fn_8002CF28() {}
void fn_8002CF2C() {}
void fn_8002CF30() {}
void fn_8002CF34() {}
void fn_8002CF38() {}
void fn_8002CF3C() {}
void fn_8002CF40() {}
void fn_8002CF44() {}
void fn_8002CF48() {}
void fn_8002CF4C() {}
void fn_8002CF50() {}
void fn_8002CF54() {}
void fn_8002CF58() {}
void fn_8002CF5C() {}
void fn_8002CF60() {}
void fn_8002CF64() {}
void fn_8002CF68() {}
void fn_8002CF6C() {}
void fn_8002CF70() {}
void fn_8002CF74() {}
void fn_8002CF78() {}
void fn_8002CF7C() {}
void fn_8002CF80() {}
void fn_8002CF84() {}
void fn_8002CF88() {}
void fn_8002CF8C() {}
void fn_8002CF90() {}
void fn_8002CF94() {}
void fn_8002CF98() {}
void fn_8002CF9C() {}
void fn_8002CFA0() {}
void fn_8002CFA4() {}
void fn_8002CFA8() {}
void fn_8002CFAC() {}
void fn_8002CFB0() {}
void fn_8002CFB4() {}
void fn_8002CFB8() {}
void fn_8002CFBC() {}
void fn_8002CFC0() {}
void fn_8002CFC4() {}
void fn_8002CFC8() {}
void fn_8002CFCC() {}
void fn_8002CFD0() {}


void fn_8002CFD4() {
    fn_800376A4();
}

void fn_8002CFF4() {}
void fn_8002CFF8() {}
void fn_8002CFFC() {}
void fn_8002D000() {}
void fn_8002D004() {}
void fn_8002D008() {}
void fn_8002D00C() {}
void fn_8002D010() {}
void fn_8002D014() {}
void fn_8002D018() {}
void fn_8002D01C() {}
void fn_8002D020() {}
void fn_8002D024() {}
void fn_8002D028() {}
void fn_8002D02C() {}
void fn_8002D030() {}
void fn_8002D034() {}
void fn_8002D038() {}
void fn_8002D03C() {}
void fn_8002D040() {}
void fn_8002D044() {}
void fn_8002D048() {}
void fn_8002D04C() {}
void fn_8002D050() {}
void fn_8002D054() {}
void fn_8002D058() {}
void fn_8002D05C() {}
void fn_8002D060() {}
void fn_8002D064() {}
void fn_8002D068() {}

void fn_8002D06C() {
    fn_8003783C();
}

void fn_8002D08C() {}
void fn_8002D090() {}
void fn_8002D094() {}
void fn_8002D098() {}
void fn_8002D09C() {}
void fn_8002D0A0() {}
void fn_8002D0A4() {}
void fn_8002D0A8() {}
void fn_8002D0AC() {}
void fn_8002D0B0() {}
void fn_8002D0B4() {}
void fn_8002D0B8() {}
void fn_8002D0BC() {}
void fn_8002D0C0() {}
void fn_8002D0C4() {}
void fn_8002D0C8() {}
void fn_8002D0CC() {}
void fn_8002D0D0() {}
void fn_8002D0D4() {}
void fn_8002D0D8() {}
void fn_8002D0DC() {}
void fn_8002D0E0() {}
void fn_8002D0E4() {}
void fn_8002D0E8() {}
void fn_8002D0EC() {}
void fn_8002D0F0() {}
void fn_8002D0F4() {}
void fn_8002D0F8() {}
void fn_8002D0FC() {}
void fn_8002D100() {}
void fn_8002D104() {}
void fn_8002D108() {}
void fn_8002D10C() {}
void fn_8002D110() {}
void fn_8002D114() {}
void fn_8002D118() {}
void fn_8002D11C() {}
void fn_8002D120() {}
void fn_8002D124() {}
void fn_8002D128() {}
void fn_8002D12C() {}
void fn_8002D130() {}
void fn_8002D134() {}
void fn_8002D138() {}
void fn_8002D13C() {}
void fn_8002D140() {}
void fn_8002D144() {}
void fn_8002D148() {}
void fn_8002D14C() {}

void fn_8002D150() {
    Event::getCurrentEventArchiveBuffer();
    fn_80121C84();
}

void fn_8002D174() {
    Event::getFrameCount();
    fn_80122680();
}

void fn_8002D198() {
    fn_80121CD0();
}

void fn_8002D1B8() {}
void fn_8002D1BC() {}
void fn_8002D1C0() {}
void fn_8002D1C4() {}
void fn_8002D1C8() {}
void fn_8002D1CC() {}
void fn_8002D1D0() {}
void fn_8002D1D4() {}
void fn_8002D1D8() {}
void fn_8002D1DC() {}
void fn_8002D1E0() {}
void fn_8002D1E4() {}
void fn_8002D1E8() {}
void fn_8002D1EC() {}
void fn_8002D1F0() {}
void fn_8002D1F4() {}
void fn_8002D1F8() {}
void fn_8002D1FC() {}
void fn_8002D200() {}
void fn_8002D204() {}
void fn_8002D208() {}
void fn_8002D20C() {}
void fn_8002D210() {}
void fn_8002D214() {}
void fn_8002D218() {}
void fn_8002D21C() {}
void fn_8002D220() {}
void fn_8002D224() {}
void fn_8002D228() {}
void fn_8002D22C() {}
void fn_8002D230() {}
void fn_8002D234() {}
void fn_8002D238() {}
void fn_8002D23C() {}
void fn_8002D240() {}

// Something about setting a strategy for "baby"
void fn_8002D244();

void fn_8002D274() {}
void fn_8002D278() {}
void fn_8002D27C() {}
void fn_8002D280() {}
void fn_8002D284() {}
void fn_8002D288() {}
void fn_8002D28C() {}
void fn_8002D290() {}
void fn_8002D294() {}
void fn_8002D298() {}
void fn_8002D29C() {}

void fn_8002D2A0() {
    fn_800377C4();
}

void fn_8002D2C0() {}
void fn_8002D2C4() {}
void fn_8002D2C8() {}
void fn_8002D2CC() {}
void fn_8002D2D0() {}
void fn_8002D2D4() {}
void fn_8002D2D8() {}
void fn_8002D2DC() {}
void fn_8002D2E0() {}
void fn_8002D2E4() {}
void fn_8002D2E8() {}
void fn_8002D2EC() {}
void fn_8002D2F0() {}
void fn_8002D2F4() {}
void fn_8002D2F8() {}
void fn_8002D2FC() {}
void fn_8002D300() {}
void fn_8002D304() {}
void fn_8002D308() {}
void fn_8002D30C() {}

// Something about setting a strategy for "dkopabody"
void fn_8002D310();

void fn_8002D344() {}
void fn_8002D348() {}
void fn_8002D34C() {}
void fn_8002D350() {}
void fn_8002D354() {}
void fn_8002D358() {}
void fn_8002D35C() {}
void fn_8002D360() {}
void fn_8002D364() {}
void fn_8002D368() {}
void fn_8002D36C() {}
void fn_8002D370() {}
void fn_8002D374() {}
void fn_8002D378() {}
void fn_8002D37C() {}
void fn_8002D380() {}
void fn_8002D384() {}
void fn_8002D388() {}
void fn_8002D38C() {}
void fn_8002D390() {}
void fn_8002D394() {}
void fn_8002D398() {}
void fn_8002D39C() {}
void fn_8002D3A0() {}
void fn_8002D3A4() {}
void fn_8002D3A8() {}
void fn_8002D3AC() {}
void fn_8002D3B0() {}
void fn_8002D3B4() {}
void fn_8002D3B8() {}
void fn_8002D3BC() {}
void fn_8002D3C0() {}
void fn_8002D3C4() {}
void fn_8002D3C8() {}
void fn_8002D3CC() {}
void fn_8002D3D0() {}
void fn_8002D3D4() {}
void fn_8002D3D8() {}
void fn_8002D3DC() {}
void fn_8002D3E0() {}
void fn_8002D3E4() {}
void fn_8002D3E8() {}
void fn_8002D3EC() {}
void fn_8002D3F0() {}
void fn_8002D3F4() {}
void fn_8002D3F8() {}
void fn_8002D3FC() {}
void fn_8002D400() {}
void fn_8002D404() {}
void fn_8002D408() {}
void fn_8002D40C() {}
void fn_8002D410() {}
void fn_8002D414() {}
void fn_8002D418() {}
void fn_8002D41C() {}
void fn_8002D420() {}
void fn_8002D424() {}
void fn_8002D428() {}
void fn_8002D42C() {}
void fn_8002D430() {}
void fn_8002D434() {}
void fn_8002D438() {}
void fn_8002D43C() {}
void fn_8002D440() {}
void fn_8002D444() {}
void fn_8002D448() {}
void fn_8002D44C() {}
void fn_8002D450() {}
void fn_8002D454() {}
void fn_8002D458() {}
void fn_8002D45C() {}
void fn_8002D460() {}
void fn_8002D464() {}
void fn_8002D468() {}
void fn_8002D46C() {}
void fn_8002D470() {}
void fn_8002D474() {}
void fn_8002D478() {}
void fn_8002D47C() {}
void fn_8002D480() {}
void fn_8002D484() {}
void fn_8002D488() {}
void fn_8002D48C() {}
void fn_8002D490() {}
void fn_8002D494() {}
void fn_8002D498() {}
void fn_8002D49C() {}
void fn_8002D4A0() {}
void fn_8002D4A4() {}
void fn_8002D4A8() {}
void fn_8002D4AC() {}
void fn_8002D4B0() {}
void fn_8002D4B4() {}
void fn_8002D4B8() {}
void fn_8002D4BC() {}
void fn_8002D4C0() {}
void fn_8002D4C4() {}
void fn_8002D4C8() {}
void fn_8002D4CC() {}
