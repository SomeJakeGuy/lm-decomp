#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include "Unsorted/MoveObj.hpp"
#include <JSystem/JGeometry/JGVec3.hpp>

class Character : public MoveObj {
public:
    Character();

    /* 0x08 */ virtual ~Character();
    /* 0x0C */ virtual void setRotation(u16 x, u16 y, u16 z);
    /* 0x10 */ virtual void vt_10();
    /* 0x14 */ virtual void vt_14();
    /* 0x18 */ virtual s32 vt_18();
    /* 0x1C */ virtual void vt_1C(JGeometry::TVec3f*);
    /* 0x20 */ virtual void vt_20(void*); // Unsure of arg type.

    // TODO reorder these to somewhat match src
    void turnToward(u16* pAngle, u16 target); // 800692E8
    static u16 fn_8006A3BC(s32, u16);

    static s32 characterInit(void*, void*);
    static Character* getCharacter(s32 idx);

    static void fn_80068EF8();
    void fn_80069058();
    void fn_80069A70();
    void fn_8006A084();

    /* 0x78C */ s32 _78C;
};
#endif
