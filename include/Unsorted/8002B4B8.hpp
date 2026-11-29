#ifndef _8002B4B8_HPP
#define _8002B4B8_HPP

#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#define MAX_EVENTS 109

class Event;
typedef s8 (*EventCheckFunc)(Event*);
typedef void (*EventFunc)();

class DiscFileInfo;
class EventInfo;
class JKRMemArchive;

class Event {
    public:
        enum EventFlags {
            EVENT_NO_LIMIT = 0x4, // When Event can be loaded an infinite amount of times.
            EVENT_ARCHIVE_LOADED = 0x10,
            EVENT_DISABLED = 0x40,
            EVENT_REQUIRES_TIME = 0x80, // Has some sort of in game time requirement to be met.
            EVENT_NO_INTERRUPT = 0x100, // No other events can interrupt this event.
            EVENT_FREEZE_PLAYER = 0x200, // Freezes the player in place before Event Starts
        };

        static s32 getEventFlags(s16);
        static s8 checkTimeRange(s32, s32);

        Event();
        void fn_8002B534(EventInfo*);
        s8 fn_8002B6D4();
        void fn_8002B7BC();
        void fn_8002BA54();
        s8 checkEventTime(s32);
        static void init(s32);
        static void add(EventInfo*);

        void fn_8002BF44();
        // Something about these gets inlined and creates a worse problem for perEvent functions later on.
        static s32 getMem3C();
        static void setFlag2();
        static s16 getCurrentEventNum();
        static u32 getCurrentEventParameter();
        static Vec getCurrentEventPosition();
        static JKRMemArchive* getCurrentEventArchiveBuffer();
        static void fn_8002BFBC();
        static void fn_8002C020();
        static s32 fn_8002C198(s32);
        static void fn_8002CB28();

        inline Vec getPosition() { return mPos; }
    
        /* 0x00 */ u32 mFlags;
        /* 0x04 */ JGeometry::TVec3f mPos;
        /* 0x10 */ EventCheckFunc _10;
        /* 0x14 */ EventCheckFunc _14;
        /* 0x18 */ EventCheckFunc _18;
        /* 0x1C */ EventFunc _1C;
        /* 0x20 */ EventFunc _20;
        /* 0x24 */ u32 _24;
        /* 0x28 */ EventFunc _28;
        /* 0x2C */ JKRMemArchive* mArchiveBuffer;
        /* 0x30 */ s32 mStartTime;
        /* 0x34 */ s32 mEndTime;
        /* 0x38 */ s16 mNum;
        /* 0x3C */ s32 _3C;
        /* 0x40 */ u32 _40;
        /* 0x44 */ f32 mArea;
        /* 0x48 */ u32 mCharacterIdx;
        /* 0x4C */ s16 mLoad;
        /* 0x4E */ s16 mTriggerFlag;
        /* 0x50 */ s16 mDisappearFlag;
        /* 0x54 */ u32 mParameter;
    
    private:
        static s8 fn_8002C250(Event*);
        static s8 fn_8002C364(Event*);
        static s8 fn_8002C590(Event*);
        static s8 fn_8002C690(Event*);
        static s8 fn_8002C798(Event*);
        static s8 fn_8002C8B4(Event*);
        static s8 fn_8002C9E0(Event*);
        static s8 fn_8002C9E8(Event*);
        static s8 fn_8002CA34(Event*);
        static s8 fn_8002CB20(Event*);
};

extern Event* gEvents; // Array of all events
extern s8 gEventFlags[MAX_EVENTS];

#endif
