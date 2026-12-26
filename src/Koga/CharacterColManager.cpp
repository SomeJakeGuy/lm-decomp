#include "Koga/CharacterColManager.hpp"
#include "Unsorted/ActorData.hpp"

CharacterColRecord* fn_800BE5C0(s32 actorType) {
    return lbl_8038E118[actorType] != nullptr ? 
        lbl_8038E118[actorType] : lbl_8038DD00[ActorData::getModelID(actorType)];
}

static const CharacterColDefault sCharacterColDefault = {
    {-1, 50.0, 0.0, 50.0, 0.0},
    {4.0, 100.0, 0.0, -50.0,0.0},
    {100.0, 100.0, 100.0, 0.0, 0.0, 0.0}
};

CharacterColElement::CharacterColElement() : mModelID(0), mIsDefault(1) {
    mSpheres.addMember(const_cast<CharacterColSphere*>(&sCharacterColDefault.mSphere));
    mRecord.mSpheres = mSpheres.getArray();
    mRecord.mSphereNum = mSpheres.getSize();
    mRecord.mShape.mType = CharacterColShape::TYPE_CYLINDER;
    mRecord.mShape.mCyl = &mCyl;
    mRecord.mShape.mBox = &mBox;
    mCyl = sCharacterColDefault.mCyl;
    mBox = sCharacterColDefault.mBox;
}

void CharacterColElement::init(s32 actorType) {
    mSpheres.resetSize();
    mModelID = ActorData::getModelID(actorType);

    CharacterColRecord* pRecord = fn_800BE5C0(actorType);

    mIsDefault = 0;
    for (s32 i = 0; i < pRecord->mSphereNum; i++) {
        CharacterColSphere* pSphere = &pRecord->mSpheres[i];
        mSpheres.addMember(pSphere);
    }

    mRecord.mSpheres = mSpheres.getArray();
    mRecord.mSphereNum = mSpheres.getSize();
    mRecord.mShape.mType = pRecord->mShape.mType;
    mRecord.mShape.mCyl = &mCyl;
    mRecord.mShape.mBox = &mBox;

    if (pRecord->mShape.mCyl != nullptr) {
        mCyl = *pRecord->mShape.mCyl;
    }

    if (pRecord->mShape.mBox != nullptr) {
        mBox = *pRecord->mShape.mBox;
    }
}

CharacterColManager::CharacterColManager() {
    mCharacterColElms = nullptr;
    mCharacterColElms = new CharacterColElement[ACTOR_COUNT];

    for (CharacterColElement* currElm = begin(); currElm != end(); currElm++) {
        currElm->init(currElm - begin()); // Some sort of index management here, idk its gross
    }
}

CharacterColElement::~CharacterColElement() {}

CharacterColManager::~CharacterColManager() {
    delete [] mCharacterColElms;
}
