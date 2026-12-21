#ifndef KOGA_800E82D8_HPP
#define KOGA_800E82D8_HPP

#include <types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

class EnThought;

namespace Koga {
    class ToolDataIter;
}

//Some stuff in Koga::ToolDataIter split. Most of these args / returns could be wrong.
void fn_800E82D8(Koga::ToolDataIter*, u32);
void fn_800E83A0(EnThought*);
s32 fn_800E8438(EnThought*);
Koga::ToolDataIter fn_800E84CC(s32);
s32 fn_800E85C8(s32);
void fn_800E87B0(u8*, s32);
void fn_800E8880(u32);
s32 fn_800E8904(void*, JGeometry::TVec3f*, void*);
void fn_800E8C40(JGeometry::TVec3f*, void*);
Koga::ToolDataIter fn_800E8D1C(const char *);
const char* fn_800E8DAC(Koga::ToolDataIter*);
void fn_800E8E0C(Koga::ToolDataIter*, u8*);
s32 fn_800E8EF4(Koga::ToolDataIter*, Vec*, void*);
void fn_800E9174(JGeometry::TVec3f*, f32, f32, f32);
void fn_800E9184(JGeometry::TVec3f*, JGeometry::TVec3f*);
bool fn_800E91B8(Koga::ToolDataIter*);
bool fn_800E9224(Koga::ToolDataIter*);
void* fn_800E9548();
s32 fn_800E8E78(Koga::ToolDataIter*);


#endif
