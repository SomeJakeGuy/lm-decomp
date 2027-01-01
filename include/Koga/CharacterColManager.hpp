#ifndef CHARACTER_COLLISION_MANAGER_HPP
#define CHARACTER_COLLISION_MANAGER_HPP

#include <dolphin/mtx.h>
#include <types.h>
#include <JSystem/JORReflexible.hpp>

#include "MR/Array.hpp"
#include "Unsorted/ActorData.hpp"

struct CharacterColRecord;
CharacterColRecord* fn_800BE59C(void*); // Probably a Character or at the very min a MoveObj
CharacterColRecord* fn_800BE5C0(s32 actorType);

struct CharacterColSphere {
    /* 0x0 */ s32 mJointIdx;
    /* 0x4 */ f32 mRadius;
    /* 0x8 */ Vec mOffset;
};

struct CharacterColCylinder {
    /* 0x0 */ f32 mRadius;
    /* 0x4 */ f32 mHeight;
    /* 0x8 */ Vec mOffset;
};

struct CharacterColBox {
    /* 0x0 */ Vec mSize;
    /* 0xC */ Vec mOffset;
};

struct CharacterColShape {
    enum ShapeType {
        TYPE_CYLINDER = 1,
        TYPE_BOX = 2,
    };

    /* 0x0 */ ShapeType mType;
    /* 0x4 */ CharacterColCylinder* mCyl;
    /* 0x8 */ CharacterColBox* mBox;
};

struct CharacterColRecord {
    /* 0x0 */ s32 mSphereNum;
    /* 0x4 */ CharacterColSphere* mSpheres;
    /* 0x8 */ CharacterColShape mShape;
};

struct CharacterColDefault {
    /* 0x00 */ CharacterColSphere mSphere;
    /* 0x14 */ CharacterColCylinder mCyl;
    /* 0x28 */ CharacterColBox mBox;
};

extern CharacterColRecord* lbl_8038E118[];
extern CharacterColRecord* lbl_8038DD00[];

// TODO Maybe a better name here
class CharacterColElement {
    public:
        CharacterColElement();
        void init(s32);
        ~CharacterColElement();

    /* Size: 0xEC */
    private:
        /* 0x00 */ CharacterColRecord mRecord;
        /* 0x14 */ u32 mModelID;
        /* 0x18 */ u8 mIsDefault;
        /* 0x1C */ MR::AssignableArray<CharacterColSphere, 8> mSpheres;
        /* 0xC0 */ CharacterColCylinder mCyl;
        /* 0xD4 */ CharacterColBox mBox;
};

class CharacterColManager : public JORReflexible {
public:
    CharacterColManager();
    /* 0x08 */ virtual ~CharacterColManager();

    inline CharacterColElement* begin() { return &mCharacterColElms[0]; }
    inline CharacterColElement* last() { return &mCharacterColElms[ACTOR_COUNT - 1]; }
    inline CharacterColElement* end() { return &mCharacterColElms[ACTOR_COUNT]; }

public:
    /* 0x04 */ CharacterColElement* mCharacterColElms;
};

#endif
