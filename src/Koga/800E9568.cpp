#include <string.h>
#include <functional>

#include "Koga/800E9568.hpp"
#include "Koga/800E634C.hpp"
#include "Koga/CharacterEventObserver.hpp"
#include "Koga/EnManager.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/MissionMode.hpp"
#include "Koga/JMPMessageSender.hpp"
#include "Sato/EnThought.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Unsorted/ActorData.hpp"
#include "Unsorted/ActorID.hpp"
#include "Unsorted/Character.hpp"
#include "Koga/ToolData.hpp"
#include "Koga/Find.hpp"


static const u32 sIYapooIDs[] = {
    ACTOR_IYAPOO1, ACTOR_IYAPOO2, ACTOR_IYAPOO3,
    ACTOR_IYAPOO4, ACTOR_IYAPOO5, ACTOR_IYAPOO6,
    ACTOR_IYAPOO7, ACTOR_IYAPOO8, ACTOR_IYAPOO9,
    ACTOR_IYAPOO10, ACTOR_IYAPOO11, ACTOR_IYAPOO12,
    ACTOR_IYAPOO13, ACTOR_IYAPOO14, ACTOR_IYAPOO15,
};

static s32 lbl_804D3F54 = -1;
static s32 lbl_804D3F58 = 3;
static s32 lbl_804D3F5C = 2;
static s32 lbl_804D3F60 = 1;

Vec* fn_800E9568(s32 appearSlotIndex) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E5564(appearSlotIndex);
}

s32 fn_800E9594(s32 appearSlotIndex) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E55AC(appearSlotIndex);
}

// https://decomp.me/scratch/Zhrs6
BOOL fn_800E95C0(s32 expectedPoint, JGeometry::TVec3f* pPos, u16* out) {
    Koga::ToolDataIter appearEntry = Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E5488(expectedPoint);
    if (!Koga::ToolDataIter::isValid(appearEntry.mToolData, appearEntry.mEntryIndex)) {
        return FALSE;
    }

    appearEntry.getValueUnchecked("pos_x", &pPos->x);
    appearEntry.getValueUnchecked("pos_y", &pPos->y);
    appearEntry.getValueUnchecked("pos_z", &pPos->z);

    if (out != nullptr) {
        u32 dir = 0;
        appearEntry.getValueUnchecked("dir_y", &dir);
        *out = dir;
    }

    return TRUE;
}

s32 fn_800E96B8(JGeometry::TVec3f* pParam_1, JGeometry::TVec3f* pParam_2, f32 param_3) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E5660(pParam_1, pParam_2, param_3);
}

s32 fn_800E96E8(JGeometry::TVec3f* pParam_1, JGeometry::TVec3f* pParam_2) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E56E4(pParam_1, pParam_2);
}

s32 fn_800E971C(JGeometry::TVec3f* pParam_1, JGeometry::TVec3f* pParam_2) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E5784(pParam_1, pParam_2);
}

Player* getPlayer(s32 param_1) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->getPlayer(param_1);
}

s32 fn_800E977C(s32 param_1, s32 param_2) {
    return Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E5868(param_1, param_2);
}

void fn_800E97B0(s32 param_1) {
    Koga::MissionMode::getMissionMode()->getEnManager()->fn_800E59D4(param_1);
}

Character* fn_800E97DC(char* param_1) {
    const char* temp2;
    Koga::unkEnManager1Wrapper temp = fn_800E98E0();

    for (Koga::unkEnManager1* currElm = temp.mBegin; currElm != temp.mEnd; currElm++) {
        if (currElm->mStatus.mState != Koga::CHARSTATE_ALIVE) {
            continue;
        }
        Koga::ToolDataIter mRef = currElm->_0->getToolDataIter();
        const char* codeName;

        if (mRef.isValid() && !mRef.getToolData()->getValue(mRef.getEntryIndex(), "CodeName", &codeName)) {
                Character* pChar = currElm->getCharacter();
                temp2 = Koga::EnTypesManager::getActorName(pChar->getActorType());
        }

        if (strcmp(temp2, param_1) == 0) {
            return currElm->getCharacter();
        }
    }

    return nullptr;
}

Koga::unkEnManager1Wrapper fn_800E98E0() {
    Koga::EnManager* pMgr = Koga::MissionMode::getMissionMode()->getEnManager();
    return pMgr->fn_800E5A00();
}

bool fn_800E9914(const char* pCodeName, char* pMessage) {
    return Koga::MissionMode::getMissionMode()->getJmpMsgSender()->sendMessage(pCodeName, pMessage);
}

s32 fn_800E9948(const char* param_1) {
    return Koga::MissionMode::sMissionMode->getEnManager()->fn_800E5BF8(param_1);
}

s32 fn_800E9974(const char* param_1) {
    return Koga::MissionMode::sMissionMode->getEnManager()->fn_800E5D18(param_1);
}

namespace Koga {
    // https://decomp.me/scratch/LLh5c
    // unkEnManager1::~unkEnManager1() {
    //     if (_0 != nullptr) {
    //         // Call some destructor through _0+0x804
    //     }
    // }

    // TODO Leaving unmatched until DAC84 is confirmed an s32 or u32
    // https://decomp.me/scratch/EmrGG
    void unkEnManager1::fn_800E9A0C(EnThought* pParam_1) {
        _0 = pParam_1;
        mStatus.mPoolIdx = Koga::EnTypesManager::getPoolIndex(pParam_1->getCharacter()->getActorType());
        mStatus.mState = CHARSTATE_ALIVE;
        _C = 0;
    }

    // https://decomp.me/scratch/IUVOm
    bool unkEnManager1::fn_800E9A58(s32 param_1) {
        mStatus.mState = CHARSTATE_ALIVE;
        _C = 0;
        bool temp = _0->fn_800C15E0(param_1);

        if (temp == 0) {
            return false;
        }

        fn_800E9CDC();
        _0->getStrategy()->init();

        return true;
    }

    // 99%, some stack mismanagement
    void unkEnManager1::fn_800E9ACC() {
        mStatus.mState = CHARSTATE_ALIVE;
        _0->fn_800C17EC();
        JGeometry::TVec3f defaultPos = JGeometry::TVec3f(-32000.0f);
        getCharacter()->setPosition(defaultPos.x, defaultPos.y, defaultPos.z);
    }

    void unkEnManager1::fn_800E9B44() {
        if (mStatus.mState == CHARSTATE_ALIVE) {
            _0->fn_800BF81C();
        }
    }

    Character* unkEnManager1::getCharacter() {
        if (_0 == nullptr) {
            return nullptr;
        }

        return _0->getCharacter();
    }

    void unkEnManager1::fn_800E9CDC() {
        ToolDataIter iter = _0->getToolDataIter();
        if (!ToolDataIter::isValid(iter.mToolData, iter.mEntryIndex)) {
            return;
        }

        fn_800E6ED0(_0);

        u8 invisible = 0;
        iter.getValueUnchecked("invisible", &invisible);
        if (invisible != 0) {
            getCharacter()->setInvisible();
        } else {
            getCharacter()->setVisible();
        }
    }

    void unkEnManager1::fn_800E9B74() {
        if (mStatus.mState != CHARSTATE_ALIVE) return;
        Character* character = getCharacter();
    }

    bool unkEnManager1::fn_800E9C38(const Koga::CharacterEvent& rEvent) {
        return _0->fn_800C0F08(rEvent);
    }
}

bool fn_800E9E04(s32 actorType) {
    return checkActorData14(actorType, std::bind1st(std::not_equal_to<s32>(), lbl_804D3F54));
}

bool fn_800E9E48(s32 actorType) {
    return checkActorData14(actorType, std::bind1st(std::equal_to<s32>(), lbl_804D3F58));
}

bool fn_800E9E8C(s32 actorType) {
    return checkActorData14(actorType, std::bind1st(std::equal_to<s32>(), lbl_804D3F5C));
}

bool fn_800E9FCC(s32 actorType) {
    if (Koga::isInList(&sIYapooIDs[0], &sIYapooIDs[15], actorType)) {
        return false;
    }

    return checkActorData14(actorType, std::bind1st(std::not_equal_to<s32>(), lbl_804D3F54)) &&
        !checkActorData14(actorType, std::bind1st(std::equal_to<s32>(), lbl_804D3F60));
}
