#ifndef EVENT_SCRIPT_HPP
#define EVENT_SCRIPT_HPP

#include <dolphin/gx/GXStruct.h>
#include <types.h>

#define FLAG_TWIN_HIDE_SEEK_HID 65 // Activates when the twins tell you to come back inside, however it is never actually used in the final game.
#define FLAG_TWIN_HIDE_SEEK_ENABLED 170;

class JKRMemArchive;

class EventScript {
    enum EventCommand {
        EVEN_CMD_INVALID = -1,
        EVENT_CMD_WINDOW = 0,
        EVENT_CMD_SAY = 1,
        EVENT_CMD_SPEAK = 2,
        EVENT_CMD_COLOR = 3,
        EVENT_CMD_CLOSEWINDOW = 4,
        EVENT_CMD_WAIT = 5,
        EVENT_CMD_LUIGISTOP = 6,
        EVENT_CMD_LUIGIFREE = 7,
        EVENT_CMD_HP = 8,
        EVENT_CMD_HPMAX = 9,
        EVENT_CMD_CAMERA = 10,
        EVENT_CMD_CAMERAWAIT = 11,
        EVENT_CMD_FLAGON = 12,
        EVENT_CMD_FLAGOFF = 13,
        EVENT_CMD_CHECKFLAG = 14,
        EVENT_CMD_CASE = 15,
        EVENT_CMD_ACTOR = 16,
        EVENT_CMD_ACT = 17,
        EVENT_CMD_LOOK = 18,
        EVENT_CMD_PATH = 19,
        EVENT_CMD_STOP = 20,
        EVENT_CMD_FREE = 21,
        EVENT_CMD_SE = 22,
        EVENT_CMD_LEVSE = 23,
        EVENT_CMD_LEVSTOP = 24,
        EVENT_CMD_BGM = 25,
        EVENT_CMD_BGM_STOP = 26,
        EVENT_CMD_KEYLOCK = 27,
        EVENT_CMD_KEYUNLOCK = 28,
        EVENT_CMD_LIGHT = 29,
        EVENT_CMD_WARP = 30,
        EVENT_CMD_POS = 31,
        EVENT_CMD_EVENTWAIT = 32,
        EVENT_CMD_ANYKEY = 33,
        EVENT_CMD_CHOICE = 34,
        EVENT_CMD_GCAMERA = 35,
        EVENT_CMD_CAMERAEND = 36,
        EVENT_CMD_COLON = 37,
        EVENT_CMD_COLOFF = 38,
        EVENT_CMD_ALPHA = 39,
        EVENT_CMD_SHADOWON = 40,
        EVENT_CMD_SHADOWOFF = 41,
        EVENT_CMD_PATHLIGHT = 42,
        EVENT_CMD_GPATHLIGHT = 43,
        EVENT_CMD_RAMDOMJMP = 44,
        EVENT_CMD_BODYON = 45,
        EVENT_CMD_BODYOFF = 46,
        EVENT_CMD_CLEARCOUNT = 47,
        EVENT_CMD_COUNTUP = 48,
        EVENT_CMD_COUNTJMP = 49,
        EVENT_CMD_FRAMESTART = 50,
        EVENT_CMD_FRAMEEND = 51,
        EVENT_CMD_SETCLEANER = 52,
        EVENT_CMD_BEAM = 53,
        EVENT_CMD_BEAMON = 54,
        EVENT_CMD_BEAMOFF = 55,
        EVENT_CMD_BEAMCUT = 56,
        EVENT_CMD_PATHLIGHTEND = 57,
        EVENT_CMD_REPLACE = 58,
        EVENT_CMD_EFFECT = 59,
        EVENT_CMD_TITLE = 60,
        EVENT_CMD_FULLSCREEN = 61,
        EVENT_CMD_NORMALSCREEN = 62,
        EVENT_CMD_MASKON = 63,
        EVENT_CMD_MASKOFF = 64,
        EVENT_CMD_WEAPON = 65,
        EVENT_CMD_NOWEAPON = 66,
        EVENT_CMD_LUIGELTON = 67,
        EVENT_CMD_LUIGELTOFF = 68,
        EVENT_CMD_GHOSTTOTAL = 69,
        EVENT_CMD_PDEMO = 70,
        EVENT_CMD_OPENING = 71,
        EVENT_CMD_CAMTARGET = 72,
        EVENT_CMD_GHOSTRESET = 73,
        EVENT_CMD_GENON = 74,
        EVENT_CMD_GENOFF = 75,
        EVENT_CMD_PLIGHT = 76,
        EVENT_CMD_HLIGHTON = 77,
        EVENT_CMD_HLIGHTOFF = 78,
        EVENT_CMD_ALLSTOP = 79,
        EVENT_CMD_ALLSTART = 80,
        EVENT_CMD_TIMESTOP = 81,
        EVENT_CMD_TIMEACTIVE = 82,
        EVENT_CMD_ACTIVE = 83,
        EVENT_CMD_COUNTJMP2 = 84,
        EVENT_CMD_DISPOFF = 85,
        EVENT_CMD_DISPON = 86,
        EVENT_CMD_ACCOUNT = 87,
        EVENT_CMD_SETLUIGI = 88,
        EVENT_CMD_ALLNOCONTROL = 89,
        EVENT_CMD_ALLCONTROL = 90,
        EVENT_CMD_WARPMOVE = 91,
        EVENT_CMD_KILL = 92,
        EVENT_CMD_THUNDERN = 93,
        EVENT_CMD_MENUON = 94,
        EVENT_CMD_MENUOFF = 95,
        EVENT_CMD_WIPEKIND = 96,
        EVENT_CMD_CAMENDFAST = 97,
        EVENT_CMD_LLIGHTON = 98,
        EVENT_CMD_LLIGHTOFF = 99,
        EVENT_CMD_SAVE = 100,
        EVENT_CMD_NECKOFF = 101,
        EVENT_CMD_NECKON = 102,
        EVENT_CMD_CAMTARGET2 = 103,
        EVENT_CMD_CHECKTELESA = 104,
        EVENT_CMD_ENDING = 105,
        EVENT_CMD_WIPETIME = 106,
        EVENT_CMD_GALLERY = 107,
        EVENT_CMD_CONTEXP = 108,
        EVENT_CMD_LUIGISTOP2 = 109,
        EVENT_CMD_LUIGIFREE2 = 110,
        EVENT_CMD_OVERLAP = 111,
        EVENT_CMD_CAMMODEON = 112,
        EVENT_CMD_CAMEMODEOFF = 113,
        EVENT_CMD_ENDLESS = 114,
        EVENT_CMD_CAMSHAKE = 115,
        EVENT_CMD_FORCEMOVE = 116,
        EVENT_CMD_TURNOFF = 117,
        EVENT_CMD_TURNON = 118,
        EVENT_CMD_HSAVE = 119,
        EVENT_CMD_TIMERSTOP = 120,
        EVENT_CMD_THUNDERN2 = 121,
        EVENT_CMD_ALPHAF = 122,
        EVENT_CMD_MANLIGHT = 123,
        EVENT_CMD_GAMEBOYOFF = 124,
        EVENT_CMD_GAMEBOYON = 125,
        EVENT_CMD_CANCEL = 126,
        EVENT_CMD_LUIGISTOP3 = 127,
        EVENT_CMD_URALUIGI = 128,
        EVENT_CMD_OMOTELUIGI = 129,
        EVENT_CMD_END = 130,
    };

    enum EventState {
        EVENT_STATE_IDLE = 0,
        EVENT_STATE_RUNNING = 1,
        EVENT_STATE_SPEAK = 2,
        EVENT_STATE_WAIT_KEY = 3,
        EVENT_STATE_WAIT_FRAMES = 4,
        EVENT_STATE_WAIT_CAMERA = 5,
        EVENT_STATE_WAIT_FLAG = 6,
        EVENT_STATE_WAIT_CHOICE = 7,
        EVENT_STATE_WARP = 8,
        EVENT_STATE_ENDING = 9,
        EVENT_STATE_ENDLESS = 10,
    };

    struct Window {
        s32 mColor;
        char mText[0x100];
    };
    public:
        EventCommand parseNextCommand();
        void setSayText();
        void setSpeakText(s32 line);
        void getMessageLine(s32 line, char* out);
        s32 parseNumArg();
        s32 parseMessageNumArg();
        void parseStrArg(char* out);
        void executeActorCmd();

        EventScript();
        
        s32 execute();
        static void fn_80065DA4();
        static void loadScript(JKRMemArchive*);
        static s32 update();

        static u8 checkFlag(u8 flagNum);
        static inline bool isFlagOn(u8 flagNum) { return checkFlag(flagNum); }
        static void setFlagOn(u8 flagNum);
        static void setFlagOff(u8 flagNum);

        static u32 getState();
        static void countUp();
        static void clearRoomFlags();
        static void clearMapFlags();

        static void setCounter(u8, u8);
        static void loadSaveFlags(u8* savedFlags);
        static void saveSaveFlags(u8* savedFlags);
        static void reset();
        
        static u32 fn_80066D74();
        
        inline EventCommand readCommand();
        inline s32 readNumArg();
        inline void readStrArg(char* out);
        inline void writeTextColors(char*& dst, s32 color);
        inline bool isShiftJIS(u8);
        inline void jumpToLabel();

        inline u8 checkFlagValue(u8* flags, u8 flagNum);
        inline void turnFlagOff(u8 flagNum);
        inline void turnFlagOn(u8 flagNum);
        inline void clearFlags(s32 start, s32 end);
        inline void reloadSaveFlags(u8* flags);
        inline void storeSaveFlags(u8* flags);

        /* 0x000 */ s16 mEventNum;
        /* 0x004 */ EventCommand mCurrentCommand;
        /* 0x008 */ u8 mCurrentWindow;
        /* 0x008 */ u8 mCounters[3];
        /* 0x00C */ u8* mScriptCursor;  // script event.txt file cursor
        /* 0x010 */ u8* mMessageBuffer; 
        /* 0x014 */ u8* mMessageCursor; // script message.txt file cursor 
        /* 0x018 */ u32 _18;
        /* 0x01C */ u32 mState;
        /* 0x020 */ u32 mWaitFrames;
        /* 0x024 */ u32 _24;
        /* 0x028 */ char mJumpLabel[16];
        /* 0x038 */ Window mWindows[4];
        /* 0x448 */ char mOptionLabels[8][32];
        /* 0x548 */ char mOptionTexts[8][32]; // Temp buffers; Only 4 can be shown
        /* 0x648 */ u8 mWaitFlag;
        /* 0x649 */ u8 _649[16];
        /* 0x659 */ u8 mEventFlags[32];
};

extern EventScript gEventScript;

#endif
