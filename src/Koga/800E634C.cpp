#include <JSystem/JGeometry/JGVec3.hpp>

#include "Koga/MapCol.hpp"
#include "Koga/ToolData.hpp"
#include "Sato/EnThought.hpp"
#include "Koga/800E634C.hpp"

// unkEnManager1::unkEnManager1() {
//     _0 = 0;
//     mState = DEFAULT_CHARSTATE;
//     _8 = 0;
// }

f32 fn_800E6C5C(EnThought* pThought) {
    JGeometry::TVec3f& charPosition = const_cast<JGeometry::TVec3f&>(pThought->getCharacter()->getPosition());
    Koga::ToolDataIter dataRef = pThought->getToolDataIter();

    if (Koga::ToolDataIter::isValid(dataRef.mToolData, dataRef.mEntryIndex)) {
        u32 floatingHeight = 0;
        dataRef.getValueUnchecked("floating_height", &floatingHeight);
        return floatingHeight;
    }

    f32 val_1 =  Koga::MapCol::sCurMapCol->fn_800BBE08(charPosition);
    f32 val_2  = Koga::MapCol::sCurMapCol->fn_800BBE2C(charPosition);

    return (val_2 - val_1) * 0.5f;
}

bool fn_800E6ED0(EnThought* pThought) {
    if (!pThought->getToolDataIter().isValid()) {
        return false;
    }

    SomeStruct temp;
    temp._0 = 0;
    temp._2 = 0;
    temp._4 = 0;
    pThought->getPosition(&temp._C);
    pThought->getDirectionNormalized(&temp._0, &temp._2, &temp._4);

    JGeometry::TVec3f vec(temp._C);

    pThought->getCharacter()->setPosition(vec.x, vec.y, vec.z);
    pThought->getCharacter()->setRotation(temp._0, temp._2, temp._4);

    return true;
}
