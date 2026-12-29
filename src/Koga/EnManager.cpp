#include <JSystem/JKernel/JKRArchive.hpp>
#include <algorithm>
#include <dolphin/mtx.h>
#include <string.h>

#include "Koga/EnManager.hpp"
#include "Koga/800E9568.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Sato/EnObjThought.hpp"
#include "Sato/EnThought.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/ToolData.hpp"
#include "Koga/MissionMode.hpp"
#include "Sato/EnemyStrategy.hpp"
#include "System/MathUtils.hpp"
#include "System/Scenes/MainGameScene.hpp"
#include "System/Scenes/MapNumber.hpp"
#include "Unsorted/800627D0.hpp"
#include "Unsorted/ActorData.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/800E634C.hpp"
#include "Unsorted/Character.hpp"
#include "System/Scenes/SceneManager.hpp"
#include "Unsorted/Player.hpp"
#include "Kawamoto/KtHata.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "macros.h"


dummy_float_data()
enemies_float_data()

EnObjThought sEnObjThought;

struct MessageState {
    const char* mMessage;
    u16 mState;

    inline bool operator==(const char* const& rMessage) {
        return strcmp(mMessage, rMessage) == 0;
    }
};

static MessageState sMessageStates[2] = {
    {"start", STRAT_STATE_104},
    {"stop", STRAT_STATE_103},
};

namespace Koga {
    bool EnManager::isLuige(const ToolDataIter &rIter) {
        for (s32 i = 0; i < SceneManager::getPlayerCount(); i++) {
            const char* name;
            if (rIter.isValid() && rIter.getValueUnchecked("name", &name) && 
                strcmp("luige", name) == 0) {
                    return true;
                }
        }

        return false;
    }

    bool EnManager::isDoorOpened(const ToolDataIter &rIter) {
        u32 doorNo;
        if (rIter.getValueUnchecked("OpenDoorNo", &doorNo)) {
            s32 num = SceneManager::getPlayerCount();
            for (s32 i = 0; i < num; i++) {
                if (fn_800AD39C(i)->mDoorsOpened->isFlagOn(static_cast<u8>(doorNo))) {
                    return true;
                }
            }
        }
        return false;
    }

    bool EnManager::isSomeCheck(s32 actorId, const ToolDataIter &rIter) {
        if (MainGameScene::sCurMapNo != MAP_MANSION) {
            return false;
        }

        JGeometry::TVec3f pos;
        rIter.getValueUnchecked("pos_x", &pos.x);
        rIter.getValueUnchecked("pos_y", &pos.y);
        rIter.getValueUnchecked("pos_z", &pos.z);
        
        u32 temp4 = fn_80017ADC(pos, -1);
        if (temp4 == 70) {
            return false;
        }

        // Something about checking fn_800E9E04
        return false;
    }

    bool EnManager::isAppearFailed(const ToolDataIter &rIter) {
        u32 percent = 100;
        if (!rIter.getValueUnchecked("appear_percent", &percent)) {
            return false;
        }

        if (randomInt() % 100 < percent) {
            return false;
        }

        return true;
    }

    bool EnManager::hasCreateName(const ToolDataIter &rIter) {
        const char* name = nullptr;
        return rIter.getValueUnchecked("create_name", &name) && strcmp(name, "----") != 0;
    }

    EnCharacterStatus EnManager::makeCharStatus(EnCharacterState state, s32 poolIdx) {
        return EnCharacterStatus(state, poolIdx);
    }

    // https://decomp.me/scratch/fWEep
    EnManager::EnManager() : mCharacterInfo(nullptr) {
        _E44 = 0;
        _804.resetSize();
        mCharacterInfo = new ToolData();
    }

    // https://decomp.me/scratch/FXGcc
    EnManager::~EnManager() {
        delete mCharacterInfo;
    }

    void EnManager::loadCharacterInfo(JKRArchive* pArc) {
        mCharacterInfo->attach(reinterpret_cast<ToolData::JMapData*>(
            pArc->getResource(MAP_JMP_FOLDER, "CharacterInfo")));
        EnManager::fn_800E52BC(mCharacterInfo);
    }

    // https://decomp.me/scratch/maIlk
    void EnManager::fn_800E46C0() {
        _E44 = 1;
        s32 maxPoint = SceneManager::getPlayerCount();

        for (s32 i = 0; i < maxPoint; i++) {
            mPlayerSpawns[i].fn_800E616C(&mPlayerSpawns[i].mPosition);
        }
        Character::fn_80068EF8();

        unkEnManager1* currElm = &_4[0];
        for (s32 j = 0; j < maxPoint; currElm++, j++) {
            PlayerSpawnPoint* appearPoint = &mPlayerSpawns[j];
            EnThought* temp4 = fn_800E5A14(nullptr);
            currElm->fn_800E9A0C(temp4);
            Character* pCharacter = currElm->getCharacter();
            appearPoint->mCharacterID = pCharacter->mCharacterID;
            EnThought* pThought = currElm->_0;
            pThought->setToolDataIter(appearPoint->mCharacterInfo, appearPoint->mCharacterInfoIdx);
            currElm->fn_800E9CDC();
        }

        u32 i2;
        s32 temp4;
        unkEnManager1* currElm2;
        unkEnManager1* startElm;

        startElm = &_4[maxPoint];
        for (i2 = 0; i2 < 4; i2++) {
            temp4 = EnTypesManager::getPoolActorType(i2);
            currElm2 = startElm;
            for (s32 k = 0; k < fn_800E5E60(i2); k++, currElm2++, startElm++) {
                EnThought* temp5 = fn_800E5A14(temp4);
                currElm2->fn_800E9A0C(temp5);
                currElm2->fn_800E9ACC();
            }
        }
    }

    bool EnManager::fn_800E4A04(s32 actorType) {
        KtHata* pHata = fn_800AD39C(0)->_60;
        
        if (ActorData::checkFlags(actorType, 1) != 0 && pHata->isFlagOn(actorType)) {
            return true;
        }

        return false;
    }

    bool EnManager::vt_0C(ToolDataIter* pIter) {
        unkEnManager2 temp(*pIter);
        if (temp.getActorType() < 0) {
            return false;
        }

        if (isLuige(temp.getToolDataIter())) { 
            return true;
        }

        if (isDoorOpened(temp.getToolDataIter())) {
            return false;
        }

        if (fn_800E4A04(temp.getActorType())) {
            return false;
        }

        if (isSomeCheck(temp.getActorType(), temp.getToolDataIter())) {
            return false;
        }

        if (isAppearFailed(temp.getToolDataIter())) {
            return false;
        }

        if (hasCreateName(temp.getToolDataIter())) {
            _804.addMember(&temp);
            return true;
        }
       
        return static_cast<bool>(fn_800E58D4(temp.getActorType(), pIter->mToolData, pIter->mEntryIndex));
    }

    bool EnManager::vt_10(ToolDataIter* pIter) {
        ToolDataIter iter(pIter->mToolData, pIter->mEntryIndex);
        if (EnTypesManager::getActorIndex(iter) < 0) {
            return false;
        }

        if (isLuige(iter)) {
            return true;
        }

        unkEnManager2 temp(*pIter);
        unkEnManager2* pTemp = std::find(_804.getFirstMember(), _804.getLastMember(), temp);
        if (pTemp != _804.getLastMember()) {
            _804.eraseMember(pTemp);
        }

        unkEnManager1* pEnMan1 = std::find_if(_4.begin(), _4.end(), IsUnkEnManager1Alive::isUnkEnMan1Alive(iter));
        if (pEnMan1 == _4.end()) {
            return false;
        }

        pEnMan1->fn_800E9ACC();
        return true;
    }

    bool EnManager::vt_14(ToolDataIter* pIter, char* pMessage) {
        ToolDataIter iter(pIter->mToolData, pIter->mEntryIndex);
        if (EnTypesManager::getActorIndex(iter) < 0) {
            return false;
        }

        if (isLuige(iter)) {
            return true;
        }

        MessageState* pState = std::find(&sMessageStates[0], &sMessageStates[1], pMessage);
        if (pState == &sMessageStates[2]) {
            return false;
        }

        unkEnManager1* pEnMan1 = std::find_if(_4.begin(), _4.end(), IsUnkEnManager1Alive::isUnkEnMan1Alive(iter));
        if (pEnMan1 == _4.end()) {
            return false;
        }

        pEnMan1->setStrategyState(pState->mState);
        return true;
    }

    void EnManager::fn_800E52BC(ToolData* pCharacterInfo) {
        s32 playerCount = SceneManager::getPlayerCount();
        u32 currAppearPoint = getLuigiAppearPoint();

        for (s32 i = 0; i < playerCount; i++) {
            s32 entryIndex = findLuigiAppearIndex(pCharacterInfo, currAppearPoint);

            if (pCharacterInfo->getDataEntryNum() <= entryIndex) {
                JGeometry::TVec3f zeroPos;
                zeroPos.setAll(0.0f);
                mPlayerSpawns[i].init(&zeroPos, nullptr, -1);
            } else {
                JGeometry::TVec3f pos;
                pCharacterInfo->getValue(entryIndex, "pos_x", &pos.x);
                pCharacterInfo->getValue(entryIndex, "pos_y", &pos.y);
                pCharacterInfo->getValue(entryIndex, "pos_z", &pos.z);

                mPlayerSpawns[i].init(&pos, pCharacterInfo, entryIndex);
            }
        }
    }

    u32 EnManager::findLuigiAppearIndex(ToolData* pCharacterInfo, u32 expectedPoint) {
        u32 out;
        s32 luigiAppearPoint = 0;

        while (true) {
            s32 fieldIndex = pCharacterInfo->searchItemInfo("name");
            luigiAppearPoint = pCharacterInfo->findEntryByValue(fieldIndex, "luige", luigiAppearPoint);
            if (luigiAppearPoint == -1) {
                return pCharacterInfo->getDataEntryNum();
            }

            out = 0;
            pCharacterInfo->getValue(luigiAppearPoint, "appear_point", &out);
            if (out == expectedPoint) {
                return luigiAppearPoint;
            }

            luigiAppearPoint++;
        }
    }

    // https://decomp.me/scratch/9kvCn
    ToolDataIter* EnManager::fn_800E5488(s32 expectedIndex) {
        ToolDataIter* out;
        ToolData* pChar = mCharacterInfo;
        s32 idx = 0;

        while (true) {
            s32 fieldIndex = pChar->searchItemInfo("name");
            idx = pChar->findEntryByValue(fieldIndex, "luige", idx);
            if (idx == -1) {
                idx = pChar->getDataEntryNum();
                break;
            }

            u32 appearPoint = 0;
            pChar->getValue(idx, "appear_point", &appearPoint);
            if (appearPoint != expectedIndex) {
                break;
            }
            idx++;
        }

        ToolData* pCharFinal = mCharacterInfo;
        if (pCharFinal->getDataEntryNum() <= idx) {
            out->setToolData(nullptr);
            out->setEntryIndex(-1);
        } else {
            out->setToolData(pCharFinal);
            out->setEntryIndex(idx);
        }

        return out;
    }

    // https://decomp.me/scratch/Ztuvi
    Vec* EnManager::fn_800E5564(s32 param_1) {
        if (_E44 != 0) {
            return fn_800AD39C(param_1)->mPos;
        }

        return &mPlayerSpawns[param_1].mPosition;
    }

    // https://decomp.me/scratch/cBw99
    u32 EnManager::fn_800E55AC(s32 param_1) {
        if (_E44 != 0) {
            return fn_800AD39C(param_1)->_24;
        }

        return mPlayerSpawns[param_1]._18;
    }

    s32 EnManager::fn_800E55F0(s32 appearSlotIndex) {
        return mPlayerSpawns[appearSlotIndex].mCharacterID;
    }

    Player* EnManager::getPlayer(s32 param_1) {
        MoveObj* player = fn_800E5634(param_1);

        return dynamic_cast<Player*>(player);
    }

    MoveObj* EnManager::fn_800E5634(s32 param_1) {
        return Character::getCharacter(fn_800E55F0(param_1));
    }

    s32 EnManager::fn_800E5660(JGeometry::TVec3f* pParam_1, JGeometry::TVec3f* out, f32 param_2) {
        JGeometry::TVec3f localOut;
        s32 result = fn_800E5784(pParam_1, &localOut);

        if (out != nullptr) {
            *out = localOut;
        }

        if (VECMag(localOut) < param_2) {
            return result;
        }

        return -1;
    }

    // https://decomp.me/scratch/AfFrv
    s32 EnManager::fn_800E5784(JGeometry::TVec3f* pParam_1, JGeometry::TVec3f* out) {
        s32 returnVal = -1;
        s32 maxAppear = SceneManager::getPlayerCount();
        f32 lowVal = MAX_FLOAT;

        if (maxAppear == 1 && out == nullptr) {
            return 0;
        }

        for (s32 i = 0; i < maxAppear; i++) {
            Vec* tVar;
            if (_E44 != 0) {
                tVar = fn_800AD39C(i)->mPos;
            } else {
                PlayerSpawnPoint* tempVar = &mPlayerSpawns[i];
                tVar = &tempVar->mPosition;
            }

            JGeometry::TVec3f localOut;
            PSVECSubtract(tVar, pParam_1, &localOut);
            f32 localMag = VECMag(localOut);

            if (localMag < lowVal) {
                if (out != nullptr) {
                    *out = localOut;
                }
                lowVal = localMag;
                returnVal = i;
            }
        }

        return returnVal;
    }

    // https://decomp.me/scratch/shICK
    s32 EnManager::fn_800E5868(s32 param_1, s32 param_2) {
        unkEnManager1* temp = fn_800E58D4(param_1, nullptr, -1);
        if (temp == nullptr) {
            return -1;
        }

        if (param_2 >= 0) {
            temp->_0->fn_800C19CC(param_2);
        }

        Character* tempObj = temp->getCharacter();
        return tempObj->mCharacterID;
    }

    unkEnManager1* EnManager::fn_800E58D4(u32 actorType, ToolData* pData, s32 entryIdx) {
        unkEnManager1* pEnMan1 = std::find_if(_4.begin(), _4.end(), 
            makeCharStatus(CHARSTATE_DEAD, EnTypesManager::getPoolIndex(actorType)));
        
        if (pEnMan1 != _4.end()) {
            pEnMan1->_0->setToolDataIter(pData, entryIdx);
            if (!pEnMan1->fn_800E9A58(actorType)) {
                pEnMan1->fn_800E9ACC();
                return nullptr;
            }

            return pEnMan1;
        }

        return nullptr;
    }

    // https://decomp.me/scratch/cYSVu
    void EnManager::fn_800E59D4(s32 characterID) {
        unkEnManager1* temp = &_4[characterID];
        temp->fn_800E9ACC();
    }

    unkEnManager1Wrapper EnManager::fn_800E5A00() {
        return unkEnManager1Wrapper(_4.begin(), _4.end());
    }

    // https://decomp.me/scratch/fm1ig
    void EnManager::fn_800E5ABC(s32 idx) {
        unkEnManager1* temp = &_4[idx];
        temp->fn_800E9B44();
    }

    s32 EnManager::fn_800E5E60(s32 idx) {
        static s32 lbl_80363B50[4] = {
            58, 20, 24, 1
        };

        return lbl_80363B50[idx];
    }


    // https://decomp.me/scratch/3EURE
    void EnManager::fn_800E5E78(const char* pCreateName) {
        unkEnManager2* it = _804.getFirstMember();
        unkEnManager1* end = &_4[0x80];

        while (it != _804.getLastMember()) {
            if (strcmp(it->getCreateName(), pCreateName) != 0) {
                it++;
                continue;
            }

            if (fn_800E58D4(it->mActorType, it->mToolData, it->mEntryIndex) != nullptr) {
                it = _804.eraseMember(it);
            }
        }
    }

    unkEnManager2::unkEnManager2() {
        mActorType = -1;
    }

    unkEnManager2::unkEnManager2(const ToolDataIter& rDest) {
        setToolDataIter(rDest.mToolData, rDest.mEntryIndex);
        mActorType = EnTypesManager::getActorIndex(ToolDataIter(mToolData, mEntryIndex));
    }

    u32 unkEnManager2::fn_800E601C() {
        JGeometry::TVec3f pos;

        mToolData->getValue(mEntryIndex, "pos_x", &pos.x);
        mToolData->getValue(mEntryIndex, "pos_y", &pos.y);
        mToolData->getValue(mEntryIndex, "pos_z", &pos.z);

        return fn_80017ADC(pos, -1);
    }

    const char* unkEnManager2::getCreateName() {
        const char* create_name = nullptr;

        if (getToolDataIter().isValid()) {
            getToolDataIter().getValueUnchecked("create_name", &create_name);
        }

        return create_name;
    }

    ToolDataIter unkEnManager2::getToolDataIter() {
        return ToolDataIter(mToolData, mEntryIndex);
    }

    void PlayerSpawnPoint::init(Vec* pPos, ToolData* pCharInfo, s32 entryIndex) {
        mCharacterInfo = pCharInfo;
        mCharacterInfoIdx = entryIndex;
        mPosition = *pPos;
    }

    void PlayerSpawnPoint::fn_800E616C(Vec* pParam_1) {
        _18 = fn_80017ADC(*pParam_1, -1);
    }
}
