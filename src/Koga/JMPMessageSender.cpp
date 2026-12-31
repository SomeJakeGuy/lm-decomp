#include <algorithm>

#include "Koga/JMPMessageSender.hpp"
#include "Koga/Find.hpp"
#include "Koga/Message.hpp"
#include "Koga/ToolData.hpp"

#include "System/Scenes/SceneManager.hpp"
#include "Unsorted/Event.hpp"
#include "Unsorted/EventScript.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/800E634C.hpp"


dummy_float_data()

extern void fn_800620F4(int);
extern void fn_800624BC(int);
extern bool fn_801883F8(int);

template<>
inline bool Koga::IsMatch<unkJmpMessageSender1, Koga::ToolDataIter>::operator()(const unkJmpMessageSender1& rElem) const {
    return rElem.mIter == mKey;
}

JmpMessageSender::JmpMessageSender() {
    _CE8 = 0;
}

JmpMessageSender::~JmpMessageSender() { }

BOOL JmpMessageSender::add(Koga::ToolData* pData) {
    if (_CBC.getSize() >= 10) {
        return FALSE;
    }

    if (pData == nullptr) return FALSE;

    _CBC.addMember(pData);
    return true;
}

BOOL JmpMessageSender::remove(Koga::ToolData* pData) {
    Koga::ToolData** pIter;
    bool removed;

    for (pIter = _CBC.getArray(); pIter != _CBC.getLastMember() && *pIter != pData; pIter++) {}

    if (pIter == _CBC.getLastMember()) {
        removed = false;
    } else {
        _CBC.eraseMember(pIter);
        removed = true;
    }

    if (!removed) {
        return false;
    }

    fn_800EB634(pData, 0, true);
    return true;
}

bool JmpMessageSender::sendMessage(const char* pCodeName, char* pMessage) {
    for (Koga::ToolData** pIter = _CBC.getArray(); pIter != _CBC.getLastMember(); pIter++) {
        s32 numEntries = (*pIter)->getDataEntryNum();
        s32 codeNameIdx = (*pIter)->searchItemInfo("CodeName");
        
        if (codeNameIdx >= 0) {
            for (s32 i = 0; i < numEntries; i++) {
                if (strcmp((*pIter)->getStringValue(i, codeNameIdx), pCodeName) == 0) {
                    return vt_18(&MessageReceiver::vt_14, Koga::ToolDataIter(*pIter, i).getPtr(), pMessage);
                }
            }
        }
    }
    return 0;
}

void JmpMessageSender::vt_0C() {
    bool temp = false;
    s32 playerCount = SceneManager::getPlayerCount();
    for (s32 i = 0; i < playerCount; i++) {
        temp |= fn_800AD39C(i)->_720;
    }

    if (temp) {
        fn_800EB1DC();
        fn_800EB27C();
        
        if (_CE8 != 0) {
            fn_800EB528();
        }
        _CE8 = 1;
        return;
    }

    if (_CE8 != 0) { 
        fn_800EB528();
        _CE8 = 0;
    }
}

void JmpMessageSender::vt_10() {
    fn_800EB1DC();
    fn_800EB27C();
    fn_800EB528();
}

// https://decomp.me/scratch/ERI2l
void JmpMessageSender::fn_800EB1DC() {
    Koga::ToolData** pIter;

    for (pIter = _CBC.getArray(); pIter != _CBC.getLastMember(); pIter++) {
        fn_800EB634(*pIter, 0, false);
    }

    for (pIter = _CBC.getArray(); pIter != _CBC.getLastMember(); pIter++) {
        fn_800EB634(*pIter, 1, false);
    }
}

void JmpMessageSender::fn_800EB528() {
    fn_800EB5CC(_CE9);
    fn_800EB564(_CE9);
}

void JmpMessageSender::fn_800EB564(u8* param_1) {
    u8* curChar = param_1;

    for (s32 i = 0; i < 262; i++, curChar++) {
        u8 val = *curChar;

        if (val != 0  && !fn_801883F8(i)) {
            fn_800620F4(i);
        }
    }
}

void JmpMessageSender::fn_800EB5CC(u8* param_1) {
    u8* curChar = param_1;

    for (s32 i = 0; i < 262; i++, curChar++) {
        u8 val = *curChar;

        if (val == 0  && !fn_801883F8(i)) {
            fn_800624BC(i);
        }
    }
}

// Need a few more functions decompiled to validate this and its name
void JmpMessageSender::fn_800EB634(Koga::ToolData* pData, s32 param_2, bool param_3) {
    if (pData == nullptr) {
        return;
    }

    s32 posXIdx = pData->searchItemInfo("pos_x");
    s32 posYIdx = pData->searchItemInfo("pos_y");
    s32 posZIdx = pData->searchItemInfo("pos_z");
    s32 appearFlagIdx = pData->searchItemInfo("appear_flag");
    s32 disappearFlagIdx = pData->searchItemInfo("disappear_flag");
    s32 eventSetNoIdx = pData->searchItemInfo("event_set_no");
    s32 stayIdx = pData->searchItemInfo("stay");
    s32 numEntries = pData->getDataEntryNum();

    for (s32 i = 0; i < numEntries; i++) {
        JGeometry::TVec3f eventPos(0.0f);
        bool stay = false;

        const Koga::ToolData::JMapData* pMap = pData->getJMapData();
        const u8* pEntry = pMap->getEntry(i);
        eventPos.x = pMap->getEntryRaw<f32>(pEntry, posXIdx);
        eventPos.y = pMap->getEntryRaw<f32>(pEntry, posYIdx);
        eventPos.z = pMap->getEntryRaw<f32>(pEntry, posZIdx);

        if (stayIdx >= 0) {
            stay = pMap->getBoolValue(pEntry, stayIdx);
        }

        u32 temp = fn_80017ADC(eventPos, -1);
        bool temp2 = fn_800E7280(static_cast<u8>(temp)) || stay;

        u32 appearFlagNo = 0;
        u32 disappearFlagNo = 0;
        u32 eventSetNo = 0;

        if (appearFlagIdx >= 0) {
            appearFlagNo = pData->getUnsignedValue<u32>(i, appearFlagIdx);
        }

        if (disappearFlagIdx >= 0) {
            disappearFlagNo = pData->getUnsignedValue<u32>(i, disappearFlagIdx);
        }

        if (eventSetNoIdx >= 0) {
            eventSetNo = pData->getUnsignedValue<u32>(i, eventSetNoIdx);
        }

        bool isEventSet = eventSetNo != 0 ? Event::hasEventFlags(eventSetNo) : false;
        bool hasAppeared = appearFlagNo != 0 ? EventScript::isFlagOn(appearFlagNo) : true;
        bool hasDisappeared = disappearFlagNo != 0 ? EventScript::isFlagOn(disappearFlagNo) : false;
        bool shouldExist = isEventSet || (hasAppeared && !hasDisappeared);

        Koga::ToolDataIter iter(pData, i);
        unkJmpMessageSender1* pElem = std::find_if(_38.getFirstMember(), _38.getLastMember(), Koga::IsMatch<unkJmpMessageSender1, Koga::ToolDataIter>(iter));

        switch (param_2) {
            case 1:
                if (pElem == _38.getLastMember() && ((temp2 && shouldExist) || param_3)) {
                    if (_38.getSize() < MAX_JMP_MESSAGE_SENDERS) {
                        _38.addMember(unkJmpMessageSender1(1, iter, temp));
                        vt_14(&MessageReceiver::vt_0C, &iter);
                    }
                }
                break;
            case 0:
                if (pElem != _38.getLastMember() && (param_3 || !temp2 || !shouldExist)) {
                    vt_14(&MessageReceiver::vt_10, pElem->mIter.getPtr());
                    _38.eraseMember(pElem);
                }
                break;
        }
    }
}

unkJmpMessageSender1::unkJmpMessageSender1() : _0(0) { }
