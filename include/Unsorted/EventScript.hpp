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
    };

    struct Window {
        s32 mColor;
        char mText[0x100];
    };
    public:
        EventCommand parseNextCommand();
        void setSayText();
        void setSpeakText(s32 line);
        void fn_80062C38();
        s32 fn_80062D68();
        s32 fn_80062DFC();
        void fn_80062E84();
        void fn_80062EE8();

        EventScript();
        
        s32 execute();
        static void fn_80065DA4();
        static void loadScript(JKRMemArchive*);
        static s32 update();

        static u8 checkFlag(u8 flagNum);
        static void setFlagOn(u8 flagNum);
        static void setFlagOff(u8 flagNum);

        static u32 fn_8006605C();
        static void fn_8006606C();
        static void clearRoomFlags();
        static void clearMapFlags();

        static void fn_80066494(u8, u8);
        static void loadSaveFlags(u8* savedFlags);
        static void saveSaveFlags(u8* savedFlags);
        static void reset();
        
        static u32 fn_80066D74();
        
        inline EventCommand readCommand();
        inline s32 readNumArg();
        inline void writeTextColors(char*& dst, s32 color);
        inline bool isShiftJIS(u8);

        inline u8 checkFlagValue(u8* flags, u8 flagNum);
        inline void turnFlagOff(u8 flagNum);
        inline void turnFlagOn(u8 flagNum);
        inline void clearFlags(s32 start, s32 end);
        inline void reloadSaveFlags(u8* flags);
        inline void storeSaveFlags(u8* flags);

        /* 0x000 */ s16 mEventNum;
        /* 0x004 */ EventCommand mCurrentCommand;
        /* 0x008 */ u8 mCurrentWindow;
        /* 0x008 */ u8 _9[3];
        /* 0x00C */ u8* mScriptCursor;  // script event.txt file cursor
        /* 0x010 */ u8* mMessageBuffer; 
        /* 0x014 */ u8* mMessageCursor; // script message.txt file cursor 
        /* 0x018 */ u32 _18;
        /* 0x01C */ u32 _1C;
        /* 0x020 */ u32 _20;
        /* 0x024 */ u32 _24;
        /* 0x028 */ u8 _28[0x10];
        /* 0x038 */ Window mWindows[4];
        /* 0x448 */ u8 _448[0x648 - 0x448];
        /* 0x648 */ u8 _648;
        /* 0x649 */ u8 _649[0x10];
        /* 0x659 */ u8 mEventFlags[32];
};

extern EventScript gEventScript;

#endif
