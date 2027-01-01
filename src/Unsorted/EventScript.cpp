#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <JSystem/JGeometry/JGVec3.hpp>
#include <JSystem/JKernel/JKRFileFinder.hpp>
#include <JSystem/JUtility/JUTGamePad.hpp>
#include <dolphin/gx/GXStruct.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "Unsorted/EventScript.hpp"
#include "Koga/GameModeUtil.hpp"
#include "System/80009584.hpp"
#include "System/MathUtils.hpp"
#include "System/Scenes/MainGameScene.hpp"
#include "System/Scenes/MapNumber.hpp"
#include "System/Scenes/Scene.hpp"
#include "System/Scenes/SceneManager.hpp"
#include "System/Scenes/SelectScene.hpp"
#include "System/ScreenTransitionCtrl.hpp"
#include "Unsorted/800627D0.hpp"
#include "Unsorted/ActorData.hpp"
#include "Unsorted/ActorID.hpp"
#include "Unsorted/Character.hpp"
#include "Unsorted/Event.hpp"
#include "Unsorted/AssortedEnManager.hpp"
#include "Koga/800E9568.hpp"
#include "Unsorted/GBHClock.hpp"
#include "Unsorted/MoveObj.hpp"
#include "Unsorted/Player.hpp"
#include "Unsorted/PlayerInteraction.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "macros.h"


#define MAX_COMMANDS 131

dummy_float_data()
enemies_float_data()

static u8 sUnusedScriptBuffer[0x1000];
EventScript gEventScript;
PlayerInteractionInfo sPlayerReaction;

static Character* sVacuumHead;
static Character* sVacuumBody;

static const GXColor sThunder1 = {191, 255, 255, 255};
static const GXColor sThunder2 = {31, 63, 255, 63};

// <COLOR> tag colors
static GXColor sTextColors[9] = {
    {255, 255, 255, 255}, {50, 255, 50, 255},
    {255, 50, 50, 255}, {255, 180, 90, 255},
    {0, 0, 0, 255}, {180, 180, 255, 255},
    {50, 255, 255, 255}, {255, 255, 0, 255},
    {255, 0, 0, 255}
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

void EventScript::jumpToLabel() {
    char label[16];
    do {
        while (parseNextCommand() != EVENT_CMD_CASE) {}
        parseStrArg(label);
    } while (strcmp(label, mJumpLabel) != 0);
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
    FORCE_DONT_INLINE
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

// Calling the inline scores worse here.
s32 EventScript::parseNumArg() {
    FORCE_DONT_INLINE
    char buffer[8];
    s32 i = 0;

    // Something funky here comparing to '('
    if (*mScriptCursor++ == '(') {
        while (*mScriptCursor != ')') {
            buffer[i++] = *mScriptCursor++;
        }
    }

    buffer[i] = '\0';
    mScriptCursor++;
    return atoi(buffer);
}

s32 EventScript::parseMessageNumArg() {
    FORCE_DONT_INLINE
    char buffer[8];
    s32 i = 0;

    // Something funky here comparing to '('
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
    FORCE_DONT_INLINE;
    s32 i = 0;

    // Something funky here comparing to '"'
    if (*mScriptCursor == '"') {}

    mScriptCursor++;
    while (*mScriptCursor != '"') {
        out[i++] = *mScriptCursor++;
    }

    out[i] = '\0';
    mScriptCursor++;
}

void EventScript::executeActorCmd() {
    char name[20];
    readStrArg(name);
    Character* chr = getCharacterByCodeName(name);
    EventScript::EventCommand cmd = readCommand();
    if (chr == nullptr) {
        return;
    }

    switch (cmd) {
        case EVENT_CMD_ACT: {
            readStrArg(mJumpLabel);
             chr->fn_800681E8(mJumpLabel);
             break;
        }
        case EVENT_CMD_LOOK: {
            readStrArg(name);
            JGeometry::TVec3f* targetPos = &getCharacterByCodeName(name)->mPosition;
            JGeometry::TVec3f diff;
            diff.sub(*targetPos, chr->mPosition);
            chr->mTargetRotY = atan2BAM(diff.z, diff.x);
            if (chr->mActorType == ACTOR_LUIGE) {
                sPlayerReaction.mLookAtTarget = targetPos;
                sendPlayerInteraction(0, INTERACTION_LOOK_AT, &sPlayerReaction);
            }
            break;
        }
        case EVENT_CMD_PATH: {
            readStrArg(name);
            void* path = fn_801879EC(ActorData::getModelID(chr->mActorType), name);
            chr->_F0 = 0.0f;
            chr->mPath = path;
            chr->mBasePathPosition = chr->mPosition;
            break;
        }
        case EVENT_CMD_DISPOFF: {
            chr->mFlags |= MoveObj::FLAG_NO_DISPLAY;
            break;
        }
        case EVENT_CMD_DISPON: {
            chr->mFlags &= ~MoveObj::FLAG_NO_DISPLAY;
            break;
        }
        case EVENT_CMD_STOP: {
            chr->mFlags |= MoveObj::FLAG_STOP_MOVEMENT;
            chr->setVelocity(CONVERT_VEC_REF(gZeroVec));
            break;
        }
        case EVENT_CMD_FREE: {
            chr->mFlags &= ~MoveObj::FLAG_STOP_MOVEMENT;
            chr->setVelocity(CONVERT_VEC_REF(gZeroVec));
            break;
        }
        case EVENT_CMD_ACTIVE: {
            chr->mFlags &= ~MoveObj::FLAG_INACTIVE;
            fn_80097F00(chr)->fn_800BF66C();
            break;
        }
        case EVENT_CMD_COLON: {
            chr->mFlags &= ~MoveObj::FLAG_NO_COLLISION;
            break;
        }
        case EVENT_CMD_COLOFF: {
            chr->mFlags |= MoveObj::FLAG_NO_COLLISION;
            break;
        }
        case EVENT_CMD_ALPHA: {
            chr->mAlpha2 = parseNumArg();
            break;
        }
        case EVENT_CMD_ALPHAF: {
            chr->mAlpha2 = chr->mAlpha1 = parseNumArg();
            break;
        }
        case EVENT_CMD_SHADOWON: {
            chr->mFlags &= ~MoveObj::FLAG_NO_BODY_SHADOW;
            break;
        }
        case EVENT_CMD_SHADOWOFF: {
            chr->mFlags |= MoveObj::FLAG_NO_BODY_SHADOW;
            break;
        }
        case EVENT_CMD_MASKON: {
            chr->mFlags &= ~MoveObj::FLAG_NO_MASK_SHADOW;
            break;
        }
        case EVENT_CMD_MASKOFF: {
            chr->mFlags |= MoveObj::FLAG_NO_MASK_SHADOW;
            break;
        }
        case EVENT_CMD_BODYON: {
            chr->mFlags &= ~MoveObj::FLAG_NO_BODY;
            break;
        }
        case EVENT_CMD_BODYOFF: {
            chr->mFlags |= MoveObj::FLAG_NO_BODY;
            break;
        }
        case EVENT_CMD_POS: {
            JGeometry::TVec3f pos;
            pos.x = readNumArg();
            pos.y = readNumArg();
            pos.z = readNumArg();
            chr->setPos(pos);
            break;
        }
        case EVENT_CMD_SETCLEANER: {
            readStrArg(name);
            sVacuumHead = getCharacterByCodeName(name);
            readStrArg(name);
            sVacuumBody = getCharacterByCodeName(name);
            // nullptr here is actually some 804D8BF0 value, but needs more decomp
            fn_800AB250(nullptr, chr, sVacuumHead, sVacuumBody);
            chr->fn_80067ACC(0, 2);
            break;
        }
        case EVENT_CMD_BEAM: {
            // Needs more decomp for some 804D8BF0 value
            break;
        }
        case EVENT_CMD_BEAMCUT: {
            // Needs more decomp for some 804D8BF0 value
            break;
        }
        case EVENT_CMD_SE: {
            u16 se = readNumArg();
            fn_8018A358(&chr->mPosition, se);
            break;
        }
        case EVENT_CMD_HP: {
            chr->mHP = parseNumArg();
            break;
        }
        case EVENT_CMD_KILL: {
            fn_800E97B0(chr->mCharacterID);
            break;
        }
    }
}

EventScript::EventScript() {
    mCurrentWindow = 0;
    mState = EVENT_STATE_IDLE;
    mScriptCursor = nullptr;
    _18 = 0;
    mWaitFrames = 0;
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
    switch (mState) {
        case EVENT_STATE_ENDLESS: {
            return 0;
        }
        case EVENT_STATE_WAIT_KEY: {
            if (sGamePad->testTrigger(JUTGamePad::A | JUTGamePad::B) == 0) {
                return 0;
            }

            if (fn_800439E4() != 0) {
                mState = EVENT_STATE_RUNNING;
                return 0;
            }

            fn_80043B98();
            return 0;
        }
        case EVENT_STATE_WAIT_FRAMES: {
            mWaitFrames--;
            if (mWaitFrames == 0) {
                break;
            }

            return 0;
        }
        case EVENT_STATE_WAIT_CAMERA: {
            if (fn_800245CC() != 0) {
                break;
            }

            return 0;
        }
        case EVENT_STATE_WAIT_FLAG: {
            if (checkFlagValue(mEventFlags, mWaitFlag)) {
                return 0;
            }

            break;
        }
        case EVENT_STATE_WAIT_CHOICE: {
            if (temp == -1) {
                return 0;
            }

            fn_80043F88();
            strcpy(mJumpLabel, mOptionLabels[temp]);
            jumpToLabel();
            break;
        }
        case EVENT_STATE_ENDING: {
            if (fn_80044058() != 0) {
                return 0;
            }

            if (sScreenTransitionCtrl.getState() != SCREEN_TRANSITION_IDLE) {
                return 0;
            }

            mState = EVENT_STATE_IDLE;
            return 0;
        }
        case EVENT_STATE_WARP: {
            sScreenTransitionCtrl.startTransitionIn();
            mState = EVENT_STATE_RUNNING;
            break;
        }
        case EVENT_STATE_IDLE: {
            Player* player = getPlayer(0);
            player->mFlags &= ~MoveObj::FLAG_STOP_MOVEMENT;
            fn_8003EA9C();
            mScriptCursor = nullptr;
            mState = EVENT_STATE_IDLE;
            mWaitFrames = 0;
            return 1;
        }
    }

    mState = EVENT_STATE_RUNNING;
    BOOL keepRunning = FALSE;
    JGeometry::TVec3f pos;
    char genName[16];
    u16 angle;
    char effectName[32];
    char effectArg[32];

    do {
        mCurrentCommand = readCommand();

        switch (mCurrentCommand) {
            case EVENT_CMD_WINDOW: {
                mCurrentWindow = readNumArg();
                break;
            }
            case EVENT_CMD_SAY: {
                setSayText();
                fn_80043BD4(mCurrentWindow, mWindows[mCurrentWindow].mText);
                mState = EVENT_STATE_RUNNING;
                break;
            }
            case EVENT_CMD_SPEAK: {
                setSpeakText(readNumArg());
                fn_80043BD4(mCurrentWindow, mWindows[mCurrentWindow].mText);
                mState = EVENT_STATE_SPEAK;
                break;
            }
            case EVENT_CMD_COLOR: {
                s32 color = readNumArg();
                mWindows[mCurrentWindow].mColor = color;
                fn_80043EAC(mCurrentWindow, color);
                break;
            }
            case EVENT_CMD_CLOSEWINDOW: {
                fn_80043DBC(readNumArg());
                break;
            }
            case EVENT_CMD_WAIT: {
                mWaitFrames = readNumArg();
                mState = EVENT_STATE_WAIT_FRAMES;
                break;
            }
            case EVENT_CMD_LUIGISTOP: {
                getPlayer(0)->mFlags |= MoveObj::FLAG_STOP_MOVEMENT;
                getPlayer(0)->setVelocity(CONVERT_VEC_REF(gZeroVec));
                getPlayer(0)->fn_80068238(0);
                break;
            }
            case EVENT_CMD_LUIGIFREE: {
                getPlayer(0)->mFlags &= ~ MoveObj::FLAG_STOP_MOVEMENT;
                break;
            }
            case EVENT_CMD_LUIGISTOP2: {
                sendPlayerInteraction(0, INTERACTION_STOP, nullptr);
                getPlayer(0)->setVelocity(CONVERT_VEC_REF(gZeroVec));
                getPlayer(0)->fn_80068238(0);
                break;
            }
            case EVENT_CMD_LUIGISTOP3: {
                sendPlayerInteraction(0, INTERACTION_STOP, nullptr);
                getPlayer(0)->setVelocity(CONVERT_VEC_REF(gZeroVec));
                break;
            }
            case EVENT_CMD_LUIGIFREE2: {
                sendPlayerInteraction(0, INTERACTION_FREE, nullptr);
                break;
            }
            case EVENT_CMD_HP: {
                sPlayerReaction.mHealth = readNumArg();
                sendPlayerInteraction(0, INTERACTION_SET_HP, &sPlayerReaction);
                break;
            }
            case EVENT_CMD_HPMAX: {
                sPlayerReaction.mMaxHealth = readNumArg();
                sendPlayerInteraction(0, INTERACTION_SET_HPMAX, &sPlayerReaction);
                break;
            }
            case EVENT_CMD_CAMERA: {
                readStrArg(mJumpLabel);
                fn_80024474(mJumpLabel);
                break;
            }
            case EVENT_CMD_GCAMERA: {
                readStrArg(mJumpLabel);
                fn_800244EC(mJumpLabel);
                break;
            }
            case EVENT_CMD_CAMERAWAIT: {
                mState = EVENT_STATE_WAIT_CAMERA;
                break;
            }
            case EVENT_CMD_FLAGON: {
                turnFlagOn(parseNumArg());
                break;
            }
            case EVENT_CMD_FLAGOFF: {
                turnFlagOff(parseNumArg());
                break;
            }
            case EVENT_CMD_CHECKFLAG: {
                s32 flag = parseNumArg();
                parseStrArg(mJumpLabel);

                if (!checkFlagValue(mEventFlags, flag)) {
                    parseStrArg(mJumpLabel);
                    jumpToLabel();
                } else {
                    jumpToLabel();
                }
                break;
            }
            case EVENT_CMD_ACTOR: {
                executeActorCmd();
                break;
            }
            case EVENT_CMD_SE: {
                fn_8018A358(nullptr, readNumArg());
                break;
            }
            case EVENT_CMD_LEVSE: {
                fn_8018A358(nullptr, readNumArg());
                break;
            }
            case EVENT_CMD_LEVSTOP: {
                fn_8018A410(nullptr, readNumArg());
                break;
            }
            case EVENT_CMD_BGM: {
                fn_8018A470(readNumArg(), 0);
                break;
            }
            case EVENT_CMD_BGM_STOP: {
                fn_8018A570(0);
                break;
            }
            case EVENT_CMD_KEYLOCK: {
                fn_8001B3D4(readNumArg(), 1);
                break;
            }
            case EVENT_CMD_KEYUNLOCK: {
                fn_8001B3D4(readNumArg(), 0);
                break;
            }
            case EVENT_CMD_LIGHT: {
                lbl_804D07C8 = readNumArg();
                break;
            }
            case EVENT_CMD_PLIGHT: {
                if (readNumArg() != 0) {
                    fn_80019B7C();
                } else {
                    fn_80019C40();
                }
                break;
            }
            case EVENT_CMD_PATHLIGHT: {
                readStrArg(mJumpLabel);
                fn_800F3D38(mJumpLabel);
                break;
            }
            case EVENT_CMD_GPATHLIGHT: {
                readStrArg(mJumpLabel);
                fn_800F3E60(mJumpLabel);
                break;
            }
            case EVENT_CMD_PATHLIGHTEND: {
                fn_800F3D2C();
                break;
            }
            case EVENT_CMD_WARP: {
                MapNumber map = static_cast<MapNumber>(readNumArg());
                SceneManager::sCurrSceneId = SCENE_BOOT;
                SceneManager::sNextMapNo = map;
                break;
            }
            case EVENT_CMD_WARPMOVE: {
                ScreenTransitionCtrl::requestTransition();
                fn_800E95C0(readNumArg(), &pos, &angle);
                getPlayer(0)->fn_80068238(0);
                getPlayer(0)->setPos(pos);
                getPlayer(0)->setTargetRotY(angle);
                mState = EVENT_STATE_WARP;
                break;
            }
            case EVENT_CMD_TITLE: {
                lbl_804D8728 = 1;
                break;
            }
            case EVENT_CMD_ENDING: {
                lbl_804D8728 = 5;
                break;
            }
            case EVENT_CMD_OPENING: {
                lbl_804D8728 = 4;
                break;
            }
            case EVENT_CMD_EVENTWAIT: {
                mWaitFlag = readNumArg();
                turnFlagOn(mWaitFlag);
                mState = EVENT_STATE_WAIT_FLAG;
                break;
            }
            case EVENT_CMD_ANYKEY: {
                mState = EVENT_STATE_WAIT_KEY;
                break;
            }
            case EVENT_CMD_CHOICE: {
                s32 n = 0;
                while (true) {
                    if (*mScriptCursor == '<') { 
                        break;
                    }

                    parseStrArg(mOptionLabels[n]);
                    getMessageLine(parseNumArg(), mOptionTexts[n]);
                    fn_80043F14(n, mOptionTexts[n]);
                    n++;
                }

                mState = EVENT_STATE_WAIT_CHOICE;
                break;
            }
            case EVENT_CMD_CAMERAEND: {
                fn_8002456C();
                break;
            }
            case EVENT_CMD_RAMDOMJMP: {
                u32 n = 0;
                while (true) {
                    if (*mScriptCursor != '"') {
                        break;
                    }
                    parseStrArg(mOptionLabels[n]);
                    n++;
                }

                strcpy(mJumpLabel, mOptionLabels[randomIntBelow(n)]);
                jumpToLabel();
                break;
            }
            case EVENT_CMD_CLEARCOUNT: {
                mCounters[0] = 0;
                break;
            }
            case EVENT_CMD_COUNTUP: {
                mCounters[0]++;
                break;
            }
            case EVENT_CMD_COUNTJMP: {
                s32 n = 0;
                while (n != mCounters[0]) {
                    if (*mScriptCursor != '"') {
                        break;
                    }

                    parseStrArg(mOptionLabels[n]);
                    n++;
                }

                parseStrArg(mOptionLabels[n]);
                strcpy(mJumpLabel, mOptionLabels[n]);
                jumpToLabel();
                break;
            }
            case EVENT_CMD_COUNTJMP2: {
                u8 counter = parseNumArg();
                s32 n = 0;
                while (n != mCounters[counter]) {
                    if (*mScriptCursor != '"') {
                        break;
                    }

                    parseStrArg(mJumpLabel);
                    n++;
                }

                parseStrArg(mJumpLabel);
                jumpToLabel();
                break;
            }
            case EVENT_CMD_FRAMESTART: {
                keepRunning = TRUE;
                break;
            }
            case EVENT_CMD_FRAMEEND: {
                keepRunning = FALSE;
                break;
            }
            case EVENT_CMD_REPLACE: {
                Koga::GameModeUtil::fn_800B9E5C();
                break;
            }
            case EVENT_CMD_EFFECT: {
                readStrArg(effectName);
                readStrArg(effectArg);
                fn_800E9914(effectName, effectArg);
                break;
            }
            case EVENT_CMD_FULLSCREEN: {
                fn_8003CDC0();
                break;
            }
            case EVENT_CMD_NORMALSCREEN: {
                fn_8003CDCC();
                break;
            }
            case EVENT_CMD_WEAPON: {
                sendPlayerInteraction(0, INTERACTION_SET_WEAPON_ON, nullptr);
                break;
            }
            case EVENT_CMD_NOWEAPON: {
                sendPlayerInteraction(0, INTERACTION_SET_WEAPON_OFF, nullptr);
                break;
            }
            case EVENT_CMD_HLIGHTON: {
                sendPlayerInteraction(0, INTERACTION_SET_HLIGHT_ON, nullptr);
                break;
            }
            case EVENT_CMD_HLIGHTOFF: {
                sendPlayerInteraction(0, INTERACTION_SET_HLIGHT_OFF, nullptr);
                break;
            }
            case EVENT_CMD_LUIGELTON: {
                sendPlayerInteraction(0, INTERACTION_SET_LUIGELT_ON, nullptr);
                break;
            }
            case EVENT_CMD_LUIGELTOFF: {
                sendPlayerInteraction(0, INTERACTION_SET_LUIGELT_OFF, nullptr);
                break;
            }
            case EVENT_CMD_GHOSTTOTAL: {
                u32 total = fn_800AD39C(0)->mGhostsCaptured;
                u32 needed = readNumArg();
                readStrArg(mJumpLabel);
                if (total >= needed) {
                    jumpToLabel();
                } else {
                    readStrArg(mJumpLabel);
                    jumpToLabel();
                }
                break;
            }
            case EVENT_CMD_PDEMO: {
                char name[36];
                readStrArg(name);
                fn_801149B8(name);
                break;
            }
            case EVENT_CMD_CAMTARGET: {
                JGeometry::TVec3f targetPos;
                char name[20];
                readStrArg(name);
                Character* target = getCharacterByCodeName(name);
                s32 offset = readNumArg();
                targetPos = target->getPosition();
                if (fn_800AD39C(0)->_28 != 0) {
                    targetPos.y -= offset;
                    targetPos.y -= 100.0f;
                } else {
                    targetPos.y += offset;
                }
                fn_80024774(targetPos, 0);
                break;
            }
            case EVENT_CMD_CAMTARGET2: {
                JGeometry::TVec3f targetPos;
                char name[20];
                readStrArg(name);
                Character* target = getCharacterByCodeName(name);
                s32 offset = readNumArg();
                targetPos = target->getPosition();
                if (fn_800AD39C(0)->_28 != 0) {
                    targetPos.y -= offset;
                    targetPos.y -= 100.0f;
                } else {
                    targetPos.y += offset;
                }
                fn_80024774(targetPos, 1);
                break;
            }
            case EVENT_CMD_GHOSTRESET: {
                sendPlayerInteraction(0, INTERACTION_SET_GHOST_RESET, nullptr);
                break;
            }
            case EVENT_CMD_GENON: {
                readStrArg(genName);
                fn_800E9914(genName, "start");
                break;
            }
            case EVENT_CMD_GENOFF: {
                readStrArg(genName);
                fn_800E9914(genName, "stop");
                break;
            }
            case EVENT_CMD_ALLSTOP: {
                fn_800618C4();
                break;
            }
            case EVENT_CMD_ALLSTART: {
                fn_8006191C();
                break;
            }
            case EVENT_CMD_ALLNOCONTROL: {
                fn_80061814();
                break;
            }
            case EVENT_CMD_ALLCONTROL: {
                fn_8006188C();
                break;
            }
            case EVENT_CMD_TIMESTOP: {
                sGBHClockEnabled = FALSE;
                break;
            }
            case EVENT_CMD_TIMEACTIVE: {
                sGBHClockEnabled = TRUE;
                break;
            }
            case EVENT_CMD_ACCOUNT: {
                fn_8000F094();
                break;
            }
            case EVENT_CMD_SETLUIGI: {
                sGlobalLuigiAppearPoint = readNumArg();
                break;
            }
            case EVENT_CMD_THUNDERN: {
                pos.x = readNumArg();
                pos.y = readNumArg();
                pos.z = readNumArg();
                // Needs some other lbl decompiled for the first arg
                fn_800874EC(nullptr, &pos, 1, sThunder1, sThunder2, 0.12f, 4.0f);
                break;
            }
            case EVENT_CMD_THUNDERN2: {
                pos.x = readNumArg();
                pos.y = readNumArg();
                pos.z = readNumArg();
                // Needs some other lbl decompiled for the first arg
                fn_800874EC(nullptr, &pos, 1, sThunder1, sThunder2, 0.12f, readNumArg());
                fn_80016474();
                break;
            }
            case EVENT_CMD_MENUOFF: {
                SceneManager::sSceneChangePending = TRUE;
                break;
            }
            case EVENT_CMD_MENUON: {
                SceneManager::sSceneChangePending = FALSE;
                break;
            }
            case EVENT_CMD_WIPEKIND: {
                ScreenTransitionCtrl::setTransitionType(ScreenTransitionType(readNumArg()));
                break;
            }
            case EVENT_CMD_WIPETIME: {
                ScreenTransitionCtrl::setTransitionLength(readNumArg());
                break;
            }
            case EVENT_CMD_CAMENDFAST: {
                fn_8002459C();
                break;
            }
            case EVENT_CMD_LLIGHTON: {
                sendPlayerInteraction(0, INTERACTION_SET_LLIGHT_ON, nullptr);
                break;
            }
            case EVENT_CMD_LLIGHTOFF: {
                sendPlayerInteraction(0, INTERACTION_SET_LLIGHT_OFF, nullptr);
                break;
            }
            case EVENT_CMD_SAVE: {
                MainGameScene::lbl_804D80C4 = 5;
                MainGameScene::lbl_804D80E8 = 0;
                break;
            }
            case EVENT_CMD_HSAVE: {
                MainGameScene::lbl_804D80C4 = 5;
                MainGameScene::lbl_804D80E8 = 1;
                break;
            }
            case EVENT_CMD_NECKOFF: {
                sendPlayerInteraction(0, INTERACTION_SET_NECK_OFF, nullptr);
                break;
            }
            case EVENT_CMD_NECKON: {
                sendPlayerInteraction(0, INTERACTION_SET_NECK_ON, nullptr);
                break;
            }
            case EVENT_CMD_CHECKTELESA: {
                mCounters[0] = 5;
                for (s32 n = 0; n < 5; n++) {
                    u32 threshold = readNumArg();
                    if (fn_800AD39C(0)->mBoosCaptured <= threshold) {
                        mCounters[0] = n;
                        break;
                    }
                }
                break;
            }
            case EVENT_CMD_GALLERY: {
                MainGameScene::lbl_804D80C4 = 6;
                fn_8018712C(Event::getCurrentEventParameter());
                break;
            }
            case EVENT_CMD_CONTEXP: {
                MainGameScene::lbl_804D80C4 = 7;
                fn_80051774();
                break;
            }
            case EVENT_CMD_OVERLAP: {
                lbl_804D86D8 = 1;
                break;
            }
            case EVENT_CMD_CAMMODEON: {
                fn_8002097C(readNumArg());
                break;
            }
            case EVENT_CMD_CAMEMODEOFF: {
                fn_800209EC(readNumArg());
                break;
            }
            case EVENT_CMD_ENDLESS: {
                mState = EVENT_STATE_ENDLESS;
                break;
            }
            case EVENT_CMD_CAMSHAKE: {
                // Requires some lbl to be further decompiled.
                fn_800203D4(0, 10.0f);
                break;
            }
            case EVENT_CMD_FORCEMOVE: {
                JGeometry::TVec3f dest;
                dest.x = readNumArg();
                dest.y = readNumArg();
                dest.z = readNumArg();
                sPlayerReaction.mForceMoveDest = &dest;
                sPlayerReaction.mForceMoveFrames = readNumArg();
                sendPlayerInteraction(0, INTERACTION_SET_FORCE_MOVE, &sPlayerReaction);
                break;
            }
            case EVENT_CMD_TURNOFF: {
                fn_800378D0(1);
                break;
            }
            case EVENT_CMD_TURNON: {
                fn_800378D0(0);
                break;
            }
            case EVENT_CMD_TIMERSTOP: {
                sPlayerReaction.mStopFrames = readNumArg();
                sendPlayerInteraction(0, INTERACTION_EVENT_PLAYER_STOP, &sPlayerReaction);
                break;
            }
            case EVENT_CMD_MANLIGHT: {
                // Requires some lbl to be further decompiled.
                fn_800AB3A8(0, 7);
                break;
            }
            case EVENT_CMD_GAMEBOYOFF: {
                sendPlayerInteraction(0, INTERACTION_SET_GAMEBOY_OFF, nullptr);
                break;
            }
            case EVENT_CMD_GAMEBOYON: {
                sendPlayerInteraction(0, INTERACTION_SET_GAMEBOY_ON, nullptr);
                break;
            }
            case EVENT_CMD_CANCEL: {
                _24 = 1;
                break;
            }
            case EVENT_CMD_URALUIGI: {
                MainGameScene::gIsHiddenMansion = TRUE;
                break;
            }
            case EVENT_CMD_OMOTELUIGI: {
                MainGameScene::gIsHiddenMansion = FALSE;
                break;
            }
            case EVENT_CMD_END: {
                fn_80043E04();
                mState = EVENT_STATE_ENDING;
                break;
            }
        }
    } while (keepRunning);
    return 0;
}

void EventScript::fn_80065DA4() {
    gEventScript.mScriptCursor = nullptr;
    gEventScript.mState = EVENT_STATE_IDLE;
    gEventScript.mWaitFrames = 0;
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
        if (gEventScript.mState == EVENT_STATE_IDLE) {
            gEventScript.mState = EVENT_STATE_RUNNING;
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

u32 EventScript::getState() {
    return gEventScript.mState;
}

void EventScript::countUp() {
    gEventScript.mCounters[0]++;
}

void EventScript::clearRoomFlags() {
    gEventScript.clearFlags(85, 170);
}

void EventScript::clearMapFlags() {
    gEventScript.clearFlags(170, 256);
}

void EventScript::setCounter(u8 param_1, u8 param_2) {
    gEventScript.mCounters[param_1] = param_2;
}

void EventScript::loadSaveFlags(u8* savedFlags) {
    gEventScript.reloadSaveFlags(savedFlags);
}

void EventScript::saveSaveFlags(u8* savedFlags) {
    gEventScript.storeSaveFlags(savedFlags);
}

void EventScript::reset() {
    gEventScript.mCurrentWindow = 0;
    gEventScript.mState = EVENT_STATE_IDLE;
    gEventScript.mScriptCursor = 0;
    gEventScript._18 = 0;
    gEventScript.mWaitFrames = 0;
    gEventScript._24 = 0;

    gEventScript.clearFlags(0, 256);
}

u32 EventScript::fn_80066D74() {
    return gEventScript._24;
}
