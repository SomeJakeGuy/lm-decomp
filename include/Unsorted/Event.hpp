#ifndef EVENT_HPP
#define EVENT_HPP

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
            EVENT_RUNNING = 0x1,
            EVENT_SCRIPT_DONE = 0x2,
            EVENT_NO_LIMIT = 0x4, // When Event can be loaded an infinite amount of times.
            EVENT_NEEDS_RESET = 0x8,
            EVENT_ARCHIVE_LOADED = 0x10,
            EVENT_UPDATED  = 0x20, // Set after per-frame function has run.
            EVENT_DISABLED = 0x40,
            EVENT_REQUIRES_TIME = 0x80, // Has some sort of in game time requirement to be met.
            EVENT_NO_INTERRUPT = 0x100, // No other events can interrupt this event.
            EVENT_FREEZE_PLAYER = 0x200, // Freezes the player in place before Event Starts

            EVENT_START_BLOCKED = EVENT_RUNNING | EVENT_NEEDS_RESET,
            EVENT_RUN_STATE = EVENT_RUNNING | EVENT_SCRIPT_DONE,
            EVENT_LOAD_STATE = EVENT_ARCHIVE_LOADED | EVENT_UPDATED,
            EVENT_NOT_ENABLED = EVENT_DISABLED | EVENT_REQUIRES_TIME,
        };

        static s32 getEventFlags(s16);
        static s8 checkTimeRange(s32, s32);

        Event();
        void updateData(EventInfo*);
        s8 canStart();
        void update();
        void end();
        s8 checkEventTime(s32);
        static void init(s32);
        static void add(EventInfo*);

        // Something about these gets inlined and creates a worse problem for perEvent functions later on.
        static void reset();
        static s32 getFrameCount();
        static void setScriptDone();
        static s16 getCurrentEventNum();
        static u32 getCurrentEventParameter();
        static Vec getCurrentEventPosition();
        static JKRMemArchive* getCurrentEventArchiveBuffer();
        static void updateAll();
        static void destroy();

        // Requires more decompiled from unkEnManager1Wrapper
        static s32 fn_8002C198(s32);
        // Some math functions? Didnt check return type/args
        // Assuming its static because its sitting between other static funcs
        static void fn_8002C250();
        static void fn_8002C364();
        static void fn_8002C590();
        static void fn_8002C690();
        static void fn_8002C798();
        static void fn_8002C8B4();
        static s32 fn_8002C9E0();
        static void fn_8002C9E8();
        static void fn_8002CA34();
        static s32 fn_8002CB20();
        static void fn_8002CB28();

        inline Vec getPosition() { return mPos; }
    
        /* 0x00 */ u32 mFlags;
        /* 0x04 */ JGeometry::TVec3f mPos;
        /* 0x10 */ EventCheckFunc mStartCheck;
        /* 0x14 */ EventCheckFunc mEndCheck;
        /* 0x18 */ EventCheckFunc mResetCheck;
        /* 0x1C */ EventFunc mOnStart;
        /* 0x20 */ EventFunc mOnUpdate;
        /* 0x24 */ u32 _24;
        /* 0x28 */ EventFunc mOnEnd;
        /* 0x2C */ JKRMemArchive* mArchiveBuffer;
        /* 0x30 */ s32 mStartTime;
        /* 0x34 */ s32 mEndTime;
        /* 0x38 */ s16 mNum;
        /* 0x3C */ s32 mFrameCount;
        /* 0x40 */ u32 mRoomInfo;
        /* 0x44 */ f32 mArea;
        /* 0x48 */ u32 mCharacterIdx;
        /* 0x4C */ s16 mLoad;
        /* 0x4E */ s16 mTriggerFlag;
        /* 0x50 */ s16 mDisappearFlag;
        /* 0x54 */ u32 mParameter;
    
    private:
        static void onEventArchiveLoad(void*, DiscFileInfo*);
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
