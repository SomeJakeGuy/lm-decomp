#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "Unsorted/EventScript.hpp"
#include "JSystem/JKernel/JKRFileFinder.hpp"
#include "JSystem/JUtility/JUTGamePad.hpp"
#include "System/80009584.hpp"
#include "System/ScreenTransitionCtrl.hpp"
#include "Unsorted/Event.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/800E9568.hpp"
#include "Unsorted/Player.hpp"
#include "Unsorted/PlayerInteraction.hpp"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/macros.h"
#include "macros.h"

#define MAX_COMMANDS 131

dummy_float_data()
enemies_float_data()

static u8 sUnusedScriptBuffer[0x1000];
EventScript gEventScript;
PlayerInteractionInfo sPlayerReaction;

// <COLOR> tag colors
static GXColor sTextColors[9] = {
    {0xFF, 0xFF, 0xFF, 0xFF}, {0x32, 0xFF, 0x32, 0xFF},
    {0xFF, 0x32, 0x32, 0xFF}, {0xFF, 0xB4, 0x5A, 0xFF},
    {0x00, 0x00, 0x00, 0xFF}, {0xB4, 0xB4, 0xFF, 0xFF},
    {0x32, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x00, 0xFF},
    {0xFF, 0x00, 0x00, 0xFF}
};

static char sCommands[MAX_COMMANDS][32] = {
    "WINDOW",
    "SAY",
    "SPEAK",
    "COLOR",
    "CLOSEWINDOW",
    "WAIT",
    "LUIGISTOP",
    "LUIGIFREE",
    "HP",
    "HPMAX",
    "CAMERA",
    "CAMERAWAIT",
    "FLAGON",
    "FLAGOFF",
    "CHECKFLAG",
    "CASE",
    "ACTOR",
    "ACT",
    "LOOK",
    "PATH",
    "STOP",
    "FREE",
    "SE",
    "LEVSE",
    "LEVSTOP",
    "BGM",
    "BGMSTOP",
    "KEYLOCK",
    "KEYUNLOCK",
    "LIGHT",
    "WARP",
    "POS",
    "EVENTWAIT",
    "ANYKEY",
    "CHOICE",
    "GCAMERA",
    "CAMERAEND",
    "COLON",
    "COLOFF",
    "ALPHA",
    "SHADOWON",
    "SHADOWOFF",
    "PATHLIGHT",
    "GPATHLIGHT",
    "RAMDOMJMP",
    "BODYON",
    "BODYOFF",
    "CLEARCOUNT",
    "COUNTUP",
    "COUNTJMP",
    "FRAMESTART",
    "FRAMEEND",
    "SETCLEANER",
    "BEAM",
    "BEAMON",
    "BEAMOFF",
    "BEAMCUT",
    "PATHLIGHTEND",
    "REPLACE",
    "EFFECT",
    "TITLE",
    "FULLSCREEN",
    "NORMALSCREEN",
    "MASKON",
    "MASKOFF",
    "WEAPON",
    "NOWEAPON",
    "LUIGELTON",
    "LUIGELTOFF",
    "GHOSTTOTAL",
    "PDEMO",
    "OPENING",
    "CAMTARGET",
    "GHOSTRESET",
    "GENON",
    "GENOFF",
    "PLIGHT",
    "HLIGHTON",
    "HLIGHTOFF",
    "ALLSTOP",
    "ALLSTART",
    "TIMESTOP",
    "TIMEACTIVE",
    "ACTIVE",
    "COUNTJMP2",
    "DISPOFF",
    "DISPON",
    "ACCOUNT",
    "SETLUIGI",
    "ALLNOCONTROL",
    "ALLCONTROL",
    "WARPMOVE",
    "KILL",
    "THUNDERN",
    "MENUON",
    "MENUOFF",
    "WIPEKIND",
    "CAMENDFAST",
    "LLIGHTON",
    "LLIGHTOFF",
    "SAVE",
    "NECKOFF",
    "NECKON",
    "CAMTARGET2",
    "CHECKTELESA",
    "ENDING",
    "WIPETIME",
    "GALLERY",
    "CONTEXP",
    "LUIGISTOP2",
    "LUIGIFREE2",
    "OVERLAP",
    "CAMMODEON",
    "CAMMODEOFF",
    "ENDLESS",
    "CAMSHAKE",
    "FORCEMOVE",
    "TURNOFF",
    "TURNON",
    "HSAVE",
    "TIMERSTOP",
    "THUNDERN2",
    "ALPHAF",
    "MANLIGHT",
    "GAMEBOYOFF",
    "GAMEBOYON",
    "CANCEL",
    "LUIGISTOP3",
    "URALUIGI",
    "OMOTELUIGI",
    "END"
};

EventScript::EventCommand EventScript::readCommand() {
    while (*mScriptCursor++ != '<') {}
    
    char cmd[256];
    s32 cursor = 0;
    while (true) {
        cmd[cursor] = *mScriptCursor++;
        if (cmd[cursor] == '>') break;
        cursor++;
    }

    cmd[cursor++] = '\0';
    for (s32 i = 0; i < MAX_COMMANDS; i++) {
        if (strcmp(cmd, sCommands[i]) == 0) {
            return EventCommand(i);
        }
    }

    return EVEN_CMD_INVALID;
}

s32 EventScript::readNumArg() {
    char buffer[8];
    s32 i = 0;
    mScriptCursor++; // Something funky here, but maybe compares to beginning '('
    while (*mScriptCursor != ')') {
        buffer[i++] = *mScriptCursor++;
    }

    buffer[i] = '\0';
    mScriptCursor++;
    return atoi(buffer);
}

void EventScript::readStrArg(char* out) {
    s32 i = 0;
    if (*mScriptCursor == '"') {
        i = 0;
    }

    mScriptCursor++;
    while (*mScriptCursor != '"') {
        out[i++] = *mScriptCursor++;
    }

    out[i] = '\0';
    mScriptCursor++;
}

bool EventScript::isShiftJIS(u8 c) {
    if (c >= 0x80 && c <= 0xBF) {
        return true;
    }
    if (c >= 0xE0 && c <= 0xFB) {
        return true;
    }
    return false;
}

u8 EventScript::checkFlagValue(u8* flags, u8 flagNum) {
    return (flags[flagNum / 8] >> (flagNum % 8)) & 1;
}

void EventScript::turnFlagOff(u8 flagNum) {
    mEventFlags[flagNum / 8] &= ~(1 << (flagNum % 8));
}

void EventScript::turnFlagOn(u8 flagNum) {
    mEventFlags[flagNum / 8] |= (1 << (flagNum % 8));
}

void EventScript::clearFlags(s32 start, s32 end) {
    for (s32 i = start; i < end; i++) {
        turnFlagOff(i);
    }
}

void EventScript::reloadSaveFlags(u8* flags) {
    for (u8 i = 0; i < 85; i++) {
        turnFlagOff(i);
    }

    for (u8 i = 0; i < 85; i++) {
        if (checkFlagValue(flags, i)) {
            setFlagOn(i);
        }
    }
}

void EventScript::storeSaveFlags(u8* flags) {
    for (u8 i = 0; i < 85; i++) {
        flags[i / 8] &= ~(1 << (i % 8));
    }

    for (u8 i = 0; i < 85; i++) {
        flags[i / 8] |= (checkFlag(i) << (i % 8));
    }
}

void EventScript::writeTextColors(char*& dst, s32 color) {
    if (color >= 8) {
        color = 0;
    }

    GXColor& textCol = sTextColors[color];
    u32 rgba = (textCol.r << 24) | (textCol.g << 16) | (textCol.b << 8) | textCol.a;
    dst += sprintf(dst, "\x1B" "CC[%08x]", rgba);
    dst += sprintf(dst, "\x1B" "GC[%08x]", rgba);
}

EventScript::EventCommand EventScript::parseNextCommand() {
    return readCommand();
}

void EventScript::setSayText() {
    FORCE_DONT_INLINE
    char* dst = mWindows[mCurrentWindow].mText;
    writeTextColors(dst, mWindows[mCurrentWindow].mColor);
    
    char curr;
    while ((curr = *mScriptCursor) != '\n') {
        if (curr == '<') {
            while (*mScriptCursor++ != '>') {}
            writeTextColors(dst, parseNumArg());
        }

        if (*mScriptCursor == '\\') {
            mScriptCursor += 2;
            dst += sprintf(dst, "\n");
        }

        *dst++ = *mScriptCursor++;
    }

    *dst = '\0';
}

void EventScript::setSpeakText(s32 line) {
    u8* src = mMessageBuffer;
    char* dst;

    for (s32 i = 0; i <= line; i++) {
        dst = mWindows[mCurrentWindow].mText;
        dst += sprintf(dst, "\x1B" "CC[%08x]", 0xFFFFFFFF);
        dst += sprintf(dst, "\x1B" "GC[%08x]", 0xFFFFFFFF);

        while (true) {
            char curr = *src;
            if (curr == '\r') {
                src += 2;
                break;
            }

            if (isShiftJIS(curr)) {
                *dst++ = *src++;
                *dst++ = *src++;
            } else if (curr == '<') {
                while (*src++ != '>') {}
                mMessageCursor = src;
                s32 color = parseMessageNumArg();
                src = mMessageCursor;
                writeTextColors(dst, color);
            } else if (curr == '\f') {
                *src += 2;
                dst += sprintf(dst, "\n");
            } else {
                *dst++ = *src++;
            }
        }
    }

    *dst = '\0';
}

void EventScript::getMessageLine(s32 line, char* out) {
    u8* src = mMessageBuffer;
    char* dst;

    for (s32 i = 0; i <= line; i++) {
        dst = out;
        while (true) {
            char curr = *src;
            if (curr == '\r') {
                src += 2;
                break;
            }

            if (isShiftJIS(curr)) {
                if (i == line) {
                    *dst++ = *src++;
                    *dst++ = *src++;
                } else {
                    src += 2;
                }
            } else if (curr == '\n') {
                if (i == line) {
                    *src += 2;
                    dst += sprintf(dst, "\n");
                } else {
                    src += 2;
                }
            } else {
                if (i == line) {
                    *dst++ = *src++;
                } else {
                    src++;
                }
            }
        }
    }

    *dst = '\0';
}

s32 EventScript::parseNumArg() {
    FORCE_DONT_INLINE
    return readNumArg();
}

s32 EventScript::parseMessageNumArg() {
    FORCE_DONT_INLINE
    char buffer[8];
    s32 i = 0;
    if (*mMessageCursor++ == '(') {
        while (*mMessageCursor != ')') {
            buffer[i++] = *mMessageCursor++;
        }
    }

    buffer[i] = '\0';
    mMessageCursor++;
    return atoi(buffer);
}

void EventScript::parseStrArg(char* out) {
    return readStrArg(out);
}

EventScript::EventScript() {
    mCurrentWindow = 0;
    _1C = 0;
    mScriptCursor = nullptr;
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

s32 EventScript::execute() {
    FORCE_DONT_INLINE;
    if (mScriptCursor == nullptr) {
        return 0;
    }

    if (Event::getCurrentEventNum() != mEventNum) {
        return 0;
    }

    s32 temp = fn_800441C4();
    switch (_1C) {
        case 10: {
            return 0;
        }
        case 3: {
            if (sGamePad->testTrigger(JUTGamePad::A | JUTGamePad::B) == 0) {
                return 0;
            }

            if (fn_800439E4() != 0) {
                _1C = 1;
                return 0;
            }

            fn_80043B98();
            return 0;
        }
        case 4: {
            _20--;
            if (_20 == 0) {
                break;
            }

            return 0;
        }
        case 5: {
            if (fn_800245CC() != 0) {
                break;
            }

            return 0;
        }
        case 6: {
            if (checkFlagValue(mEventFlags, _648)) {
                return 0;
            }

            break;
        }
        case 7: {
            if (temp == -1) {
                return 0;
            }

            fn_80043F88();
            // Some strcpy and then sort of double do while loop?
            break;
        }
        case 9: {
            if (fn_80044058() != 0) {
                return 0;
            }

            if (sScreenTransitionCtrl.getState() != 0) {
                return 0;
            }

            _1C = 0;
            return 0;
        }
        case 8: {
            sScreenTransitionCtrl.startTransitionIn();
            _1C = 1;
            break;
        }
        case 0: {
            Player* player = getPlayer(0);
            player->mFlags &= ~0x10;
            fn_8003EA9C();
            mScriptCursor = nullptr;
            _1C = 0;
            _20 = 0;
            return 1;
        }
    }

    _1C = 1;
    BOOL keepRunning = FALSE;

    do {
        mCurrentCommand = readCommand();

        // Switch case for every EventCommand
        switch (mCurrentCommand) {
            case EVENT_CMD_WINDOW:
                mCurrentWindow = readNumArg();
                break;
            case EVENT_CMD_SAY:
                setSayText();
                fn_80043BD4(mCurrentWindow, mWindows[mCurrentWindow].mText);
                _1C = 1;
                break;
            case EVENT_CMD_SPEAK:
                setSpeakText(readNumArg());
                fn_80043BD4(mCurrentWindow, mWindows[mCurrentWindow].mText);
                _1C = 2;
                break;
            case EVENT_CMD_COLOR:
                s32 color = readNumArg();
                mWindows[mCurrentWindow].mColor = color;
                fn_80043EAC(mCurrentWindow, color);
                break;
        }
    } while (keepRunning);
    return 0;
}

void EventScript::fn_80065DA4() {
    gEventScript.mScriptCursor = nullptr;
    gEventScript._1C = 0;
    gEventScript._20 = 0;
    fn_8003EA9C();
}

void EventScript::loadScript(JKRMemArchive* pArch) {
    gEventScript.mScriptCursor = nullptr;
    fn_8003EAA8();
    JKRFileFinder* pFind = pArch->getFirstFile("/text");
    if (pFind == nullptr) {
        return;
    }
    if (!pFind->isAvailable()) {
        delete pFind;
        return;
    }

    u8* script = reinterpret_cast<u8*>(pArch->getResource(0, pFind->mBase.mFileName));
    if (script == nullptr) {
        gEventScript.mScriptCursor = nullptr;
    } else {
        gEventScript.mEventNum = Event::getCurrentEventNum();
        gEventScript.mScriptCursor = script;
        gEventScript._24 = 0;
        if (gEventScript._1C == 0) {
            gEventScript._1C = 1;
        }
    }
    delete pFind;

    pFind = pArch->getFirstFile("/message");
    if (pFind == nullptr) {
        return;
    }
    if (!pFind->isAvailable()) {
        delete pFind;
        return;
    }

    u8* message = reinterpret_cast<u8*>(pArch->getResource(0, pFind->mBase.mFileName));
    if (message == nullptr) {
        return;
    }

    gEventScript.mMessageBuffer = message;
    delete pFind;
}

s32 EventScript::update() {
    return gEventScript.execute();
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
    gEventScript.mCurrentWindow = 0;
    gEventScript._1C = 0;
    gEventScript.mScriptCursor = 0;
    gEventScript._18 = 0;
    gEventScript._20 = 0;
    gEventScript._24 = 0;

    gEventScript.clearFlags(0, 256);
}

u32 EventScript::fn_80066D74() {
    return gEventScript._24;
}
