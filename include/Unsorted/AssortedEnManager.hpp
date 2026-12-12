#ifndef ASSORTED_EN_MANAGER_HPP
#define ASSORTED_EN_MANAGER_HPP

#include <JSystem/JUtility/JUTColor.hpp>
#include <JSystem/JGeometry/JGVec3.hpp>

class Character;

void* fn_800AD3C0();
void* fn_800AD39C(long); //Probably a player object, unsure
void fn_800AD54C(s32, int, void*);
void fn_800AB3A8(void*, s32);
void fn_8002456C();
void fn_80043E04();
void fn_8000F094();
void fn_800F3D2C();
void fn_800F3F9C();
void fn_800F3D2C();
u32 fn_80017ADC(JGeometry::TVec3f, int);
u32 fn_80187920(u32); // Probably not a u32 return, much more complex, but probably some JAudio stuff
void* fn_801879EC(u32, char*);
void fn_80121C38();
void fn_80122654();
void fn_80121CD0();
void fn_800376A4();
void fn_8003783C();
void fn_80121C84();
void fn_80122680();
void fn_800377C4();
void fn_800126CC(u8, u32);
bool fn_80037700();
u32 fn_8018D48C(u16, u16, u16, u16);
void fn_80018E6C();
void fn_8003EA9C();
s32 fn_800441C4();
s32 fn_800439E4();
void fn_80043B98();
s32 fn_800245CC();
void fn_80043F88();
s32 fn_80044058();
void fn_80043BD4(u8, char*);
void fn_8003EAA8();
void fn_80043EAC(u8, s32);
void fn_80043DBC(s32);
void fn_80043F14(s32, char*);
void fn_80024474(char*);
void fn_800244EC(char*);
void fn_8002456C();
void fn_8002459C();
void fn_801149B8(char*);
void fn_80016474();
void fn_8018A350(void*, s32);
void fn_8018A410(void*, s32);
void fn_8018A470(s32, s32);
void fn_8018A570(s32);
void fn_8001B3D4(s32, s32);
void fn_800F3D2C();
void fn_800F3D38(char*);
void fn_800F3E60(char*);
void fn_8003CDC0();
void fn_8003CDCC();
void fn_80024774(JGeometry::TVec3f, s32);
void fn_800618C4();
void fn_8006191C();
void fn_80061814();
void fn_8006188C();
void fn_800874EC(void*, JGeometry::TVec3f*, s32, JUtility::TColor, JUtility::TColor, f32, f32);
void fn_8018712C(u32);
void fn_80051774();
void fn_8002097C(s32);
void fn_800209EC(s32);
void fn_800203D4(void*, f32);
void fn_800378D0(s32);
void fn_80097F00(Character*);
void fn_800BF66C();
void fn_800AB250(void*, Character*, Character*, Character*); // Attaches the Poltergust to the arg1/actor
void fn_8018A358(JGeometry::TVec3f*, u16); // Maybe play sound effect at position?

extern s32 lbl_804D07C8;
extern u32 lbl_804D8178;
extern s32 lbl_804D8728;
extern s32 lbl_804D86D8;
extern u8 lbl_804D817C;

#endif
