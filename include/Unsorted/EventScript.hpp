#ifndef EVENT_SCRIPT_HPP
#define EVENT_SCRIPT_HPP

#include <types.h>

#define FLAG_TWIN_HIDE_SEEK_HID 65 // Activates when the twins tell you to come back inside, however it is never actually used in the final game.
#define FLAG_TWIN_HIDE_SEEK_ENABLED 170;

class JKRMemArchive;

class EventScript {
    public:
        EventScript();
        s32 fn_8006385C();
        static void fn_80065DA4();
        static void fn_80065DDC(JKRMemArchive*);
        static s32 fn_80065F7C();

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
        

        inline u8 checkFlagValue(u8* flags, u8 flagNum) {
            return (flags[flagNum / 8] >> (flagNum % 8)) & 1;
        }

        inline void turnFlagOff(u8 flagNum) {
            mEventFlags[flagNum / 8] &= ~(1 << (flagNum % 8));
        }

        inline void turnFlagOn(u8 flagNum) {
            mEventFlags[flagNum / 8] |= (1 << (flagNum % 8));
        }

        inline void clearFlags(s32 start, s32 end) {
            for (s32 i = start; i < end; i++) {
                turnFlagOff(i);
            }
        }

        inline void reloadSaveFlags(u8* flags) {
            for (u8 i = 0; i < 85; i++) {
                turnFlagOff(i);
            }

            for (u8 i = 0; i < 85; i++) {
                if (checkFlagValue(flags, i)) {
                    setFlagOn(i);
                }
            }
        }

        inline void storeSaveFlags(u8* flags) {
            for (u8 i = 0; i < 85; i++) {
                flags[i / 8] &= ~(1 << (i % 8));
            }

            for (u8 i = 0; i < 85; i++) {
                flags[i / 8] |= (checkFlag(i) << (i % 8));
            }
        }

        /* 0x00 */ u32 _0;
        /* 0x04 */ u32 _4;
        /* 0x08 */ u8 _8;
        /* 0x08 */ u8 _9[3];
        /* 0x0C */ u32 _C;
        /* 0x10 */ u32 _10;
        /* 0x14 */ u32 _14;
        /* 0x18 */ u32 _18;
        /* 0x1C */ u32 _1C;
        /* 0x20 */ u32 _20;
        /* 0x24 */ u32 _24;
        /* 0x28 */ u32 _28;
        /* 0x2C */ u32 _2C;
        /* 0x30 */ u8 _30[0x659-0x30];
        /* 0x659 */ u8 mEventFlags[32];
};

extern EventScript gEventScript;

#endif
