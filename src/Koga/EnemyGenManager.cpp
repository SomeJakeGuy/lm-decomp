#include <algorithm>
#include <string.h>
#include <dolphin/macros.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Koga/Find.hpp"
#include "Koga/GeneratorEvent.hpp"
#include "Koga/EnemyGenManager.hpp"
#include "Koga/EnManager.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/MissionMode.hpp"
#include "Koga/ToolData.hpp"
#include "Sato/EnemyStrategy.hpp"
#include "Sato/EnZako.hpp"
#include "Sato/SaEnGenUtility.hpp"
#include "macros.h"


dummy_float_data()

template<>
inline bool Koga::IsMatch<EnemyGenerator, Koga::ToolDataIter>::operator()(const EnemyGenerator& rElem) const {
    return rElem.fn_800C2784().isSameRow(mKey);
}

EnemyGenerator::EnemyGenerator() {
    fn_800C2500();
}

void EnemyGenerator::fn_800C2500() {
   mGenInfo.mToolData = nullptr;
   mGenInfo.mEntryIndex = 0;
   _810 = 0;
   mGenPath.reset();
   _820.resetSize();
   _870 = 0;
   destroyStrategy();
   fn_800C2560();
}

void EnemyGenerator::fn_800C2560() {
    _860 = 0;
}

EnemyGenerator::~EnemyGenerator() {}

// https://decomp.me/scratch/GhkkW
EnZako* EnemyGenerator::fn_800C25F0(s32 param_1, s32 param_2) {
    if (fn_800C2830("max_enemy") != nullptr && fn_800C2830("max_enemy") <= _860) {
        return nullptr;
    }

    s32 temp2 = _820.getSize();
    if (fn_800C2830("max_enemy_once") <= temp2) {
        return nullptr;
    }

    if (!(_870 & 0x2)) {
        JGeometry::TVec3f pos = mPos;
        // Does something with with mPos
    }

    if (!(_870 & 0x1)) {
        if (!fn_800E7174(&mPos, -1)) {
            return nullptr;
        }
    }

    if (_820.getSize() >= 0xF) {
        return nullptr;
    }

    if (Koga::EnManager::fn_800E4A04(param_1)) {
        return nullptr;
    }

    s32 sVal = _810->fn_800E5868(param_1, param_2);
    if (sVal < 0) {
        return nullptr;
    }

    EnThought* enChar = _810->fn_800E5A80(sVal);
    EnZako* eZako = dynamic_cast<EnZako*>(enChar);
    eZako->setGenerator(this);
    _820.addMember(eZako);
    _860++;
    return eZako;
}

Koga::ToolDataIter EnemyGenerator::fn_800C2784() const {
    return Koga::ToolDataIter(mGenInfo.mToolData, mGenInfo.mEntryIndex);
}

Koga::ToolData* EnemyGenerator::initGenPath() {
    if (!mGenPath.getJMapData()) {
        Koga::ToolDataIter ref(mGenInfo.mToolData, mGenInfo.mEntryIndex);
        const char* pathName = nullptr;
        bool isValid = ref.getToolData() != nullptr && ref.getEntryIndex() >= 0;

        if (isValid && ref.getToolData()->getValue(ref.getEntryIndex(), "path_name", &pathName) && pathName != nullptr) {
            mGenPath.attach(Koga::GameModeUtil::getPathResource(pathName));
        }
    }

    return &mGenPath;
}

// https://decomp.me/scratch/QFptY
s32 EnemyGenerator::fn_800C2830(const char* pKeyName) {
    u32 out = 0;
    Koga::ToolDataIter ref = mGenInfo;
    ref.getToolData()->getValue(ref.getEntryIndex(), pKeyName, &out);
    return out;
}

void EnemyGenerator::fn_800C287C(EnThought* pThought) {
    EnZako* zako = dynamic_cast<EnZako*>(pThought);
    EnZako** iter = std::find(_820.getFirstMember(), _820.getLastMember(), zako);
    _820.eraseMember(iter);

    Koga::Observer<GeneratorEvent, void>* observer = dynamic_cast<Koga::Observer<GeneratorEvent, void>*>(getStrategy());
    if (observer) {
        GeneratorEvent msg;
        msg.mMessage = GeneratorEvent::MESSAGE_0;
        msg.mThought = zako;
        observer->receiveMessage(&msg);
    }
}

namespace Koga {
    EnemyGenManager::EnemyGenManager()  {
        _8 = true;
        mEnemyGens = new EnemyGenerator[MAX_ENEMY_GENS];
    }

    EnemyGenManager::~EnemyGenManager() {
        delete [] mEnemyGens;
    }

    // https://decomp.me/scratch/w96BL
    bool EnemyGenManager::vt_0C(Koga::ToolDataIter* pIter) {
        const char* entryName;
        Koga::ToolDataIter iter(pIter->mToolData, pIter->mEntryIndex);
        if (!iter.getToolData()->getValue(iter.getEntryIndex(), "name", &entryName)) {
            return false;
        }

        if (strcmp(entryName, "generator") != 0) {
            return false;
        }

        EnemyGenerator* freeGen = std::find_if(begin(), end(), EnemyGenerator::isFree);
        if (freeGen != end()) {
            const char* genType = "";
            iter.getValueUnchecked("type", &genType);
            s32 actorType = EnTypesManager::getActorIndex(genType);
            // Some call to 800DAC54

            freeGen->setGenInfo(pIter->mToolData, pIter->mEntryIndex);
            freeGen->_814 = 0; //uVar1
            freeGen->_810 = MissionMode::sMissionMode->getEnManager();

            // Looks like it does something with taht result from that 800DAC54 call
            freeGen->destroyStrategy();
            freeGen->setStrategy(0); // uses the above result;
            // Some call to fn_800C1BAC, which looks to be in EnThought?

            ToolDataIter genIter = freeGen->mGenInfo;
            genIter.getValueUnchecked("pos_x", &freeGen->mPos.x);
            genIter.getValueUnchecked("pos_y", &freeGen->mPos.y);
            genIter.getValueUnchecked("pos_z", &freeGen->mPos.z);

            freeGen->getStrategy()->init();
        }
        return true;
    }

    // https://decomp.me/scratch/2kU0Q
    bool EnemyGenManager::vt_10(Koga::ToolDataIter* pIter) {
        ToolDataIter iter(pIter->mToolData, pIter->mEntryIndex);
        const char* isGenerator;

        if (!iter.getValueUnchecked("name", &isGenerator)) {
            return false;
        }

        if (strcmp(isGenerator, "generator") != 0) {
            return false;
        }

        EnemyGenerator* enGen = std::find_if(begin(), end(), IsMatch<EnemyGenerator, ToolDataIter>(iter));
        if (enGen == end()) {
            return false;
        }

        for (EnZako** pZako = enGen->_820.getArray(); pZako != enGen->_820.getLastMember(); pZako++) {
            (*pZako)->mGenerator = nullptr;
            (*pZako)->fn_800C0EBC();
        }

        enGen->fn_800C2500();
        return true;
    }

    // https://decomp.me/scratch/Js1a9
    bool EnemyGenManager::vt_14(Koga::ToolDataIter* pIter, char* message) {
        ToolDataIter iter(pIter->mToolData, pIter->mEntryIndex);
        const char* isGenerator;

        if (!iter.getValueUnchecked("name", &isGenerator)) {
            return false;
        }

        if (strcmp(isGenerator, "generator") != 0) {
            return false;
        }

        EnemyGenerator* enGen = std::find_if(begin(), end(), IsMatch<EnemyGenerator, ToolDataIter>(iter));
        if (enGen == end()) {
            return false;
        }

        if (strcmp(message, "start") == 0) {
            enGen->getStrategy()->setNextState(0x104);
        } else if (strcmp(message, "stop") == 0) {
            enGen->getStrategy()->setNextState(0x103);
        } else {
            return false;
        }

        return true;
    }

    void EnemyGenManager::fn_800C2F44() {
        if (_8 == 0) {
            return;
        }

        for (EnemyGenerator* curr = begin(); curr != end(); curr++) {
            if (curr->getStrategy() != nullptr) {
                curr->updateStrategy();
            }
        }
    }
}

EnemyStrategy* EnemyGenerator::getGenStrategy() const {
    return getStrategy();
}
