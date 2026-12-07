#include "Unsorted/EventScript.hpp"
#include "Unsorted/Event.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "dolphin/macros.h"
#include "macros.h"

dummy_float_data()
enemies_float_data()

static u8 sUnusedScriptBuffer[0x1000];
EventScript gEventScript;
//static s16 sCurrentEventNum;

EventScript::EventScript() {
    _8 = 0;
    _1C = 0;
    _C = 0;
    _18 = 0;
    _20 = 0;
    _24 = 0;

    // Calling clearFlags here doesnt match and cause the compiler to unroll weirdly.
    for (s32 i = 0; i < 256; i+=8) {
        for (u8 j = 0; j < 8; j++) {
            turnFlagOff(i + j);
        }
    }
}

s32 EventScript::fn_8006385C() {
    FORCE_DONT_INLINE;
    if (_C == 0) {
        return 0;
    }

    s16 currNum = Event::getCurrentEventNum();
    if (currNum == 0) {
        return 0;
    }

    return 1;
}

void EventScript::fn_80065DA4() {
    gEventScript._C = 0;
    gEventScript._1C = 0;
    gEventScript._20 = 0;
    fn_8003EA9C();
}

void EventScript::fn_80065DDC() {

    void setFlagOn(u8 flagNum) {
        lbl_803D2D40.flags[flagNum / 8] |= (1 << (flagNum % 8));
    }

    void setFlagOff(u8 flagNum) {
        lbl_803D2D40.flags[flagNum / 8] &= ~(1 << (flagNum % 8));
    }

    u32 fn_8006605C() {
        return lbl_803D2D40._1C;
    }

    void fn_8006606C() {
        lbl_803D2D40._9[0] += 1;
    }

    void fn_80066494(u8 param_1, u8 param_2) {
        lbl_803D2D40._9[param_1] = param_2;
    }

    // https://decomp.me/scratch/0UKNU
    // This will more likely match up when the struct/object is not some global var.
    void fn_80066B9C() {
        lbl_803D2D40._1008 = 0;
        lbl_803D2D40._101C = 0;
        lbl_803D2D40._100C = 0;
        lbl_803D2D40._1018 = 0;
        lbl_803D2D40._1020 = 0;
        lbl_803D2D40._1024 = 0;

        for (u32 i = 0; i < 256; i += 8) {
            for (u8 j = 0; j < 8; j++) {
                u8 flagAddr = j + i;
                lbl_803D2D40._1659[flagAddr / 8] &= ~(1 << (flagAddr % 8));
            }
        }

    }
}

s32 EventScript::fn_80065F7C() {
    gEventScript.fn_8006385C();
}

u8 EventScript::checkFlag(u8 flagNum) {
    return gEventScript.checkFlagValue(gEventScript.mEventFlags, flagNum);
}

void EventScript::setFlagOn(u8 flagNum) {
    gEventScript.turnFlagOn(flagNum);
}

void EventScript::setFlagOff(u8 flagNum) {
    gEventScript.turnFlagOff(flagNum);
}

u32 EventScript::fn_8006605C() {
    return gEventScript._1C;
}

void EventScript::fn_8006606C() {
    gEventScript._9[0]++;
}

void EventScript::clearRoomFlags() {
    gEventScript.clearFlags(85, 170);
}

void EventScript::clearMapFlags() {
    gEventScript.clearFlags(170, 256);
}

void EventScript::fn_80066494(u8 param_1, u8 param_2) {
    gEventScript._9[param_1] = param_2;
}

void EventScript::loadSaveFlags(u8* savedFlags) {
    gEventScript.reloadSaveFlags(savedFlags);
}

void EventScript::saveSaveFlags(u8* savedFlags) {
    gEventScript.storeSaveFlags(savedFlags);
}

void EventScript::reset() {
    gEventScript._8 = 0;
    gEventScript._1C = 0;
    gEventScript._C = 0;
    gEventScript._18 = 0;
    gEventScript._20 = 0;
    gEventScript._24 = 0;

    gEventScript.clearFlags(0, 256);
}

u32 EventScript::fn_80066D74() {
    return gEventScript._24;
}
