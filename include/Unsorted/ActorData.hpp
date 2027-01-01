#ifndef ACTORLIST_HPP
#define ACTORLIST_HPP

#include <types.h>
#include <JSystem/JUtility/JUTColor.hpp>

#include "Unsorted/ActorID.hpp"

// This could actually be just CharacterData instead and actually be apart of Character.cpp? Unsure.
class ActorData {
    public:
        /* 0x00 */ u32 mModelID; // Row in model tables, i.e. 0 = luige.mdl
        /* 0x04 */ u16 _4;
        /* 0x06 */ u16 _6; // Un-used?
        /* 0x08 */ u16 mFlags; // TODO make a bitflag struct/enum maybe?
        /* 0x0C */ u32 _C; // Could be void* based on functions that call getActorData, but would need to confirm
        /* 0x10 */ u32 _10; // Could be void* based on functions that call getActorData, but would need to confirm
        /* 0x14 */ s16 _14;
        /* 0x18 */ const char* mActorName;
 
        // This might make more sense in a Util class, unsure at this time without digging more.
        static u32 getModelID(s32 actorType);
        static u16 fn_8006A36C(s32 actorType);
        static u32 getEnemyBrightColor(s32);
        static const char* getActorName(s32 actorType);
        static u32 checkFlags(s32 actorType, u32 flag);
        static ActorData* getActorData(s32 actorType);
};

template<class Predicate>
bool checkActorData14(s32 actorType, Predicate pred) {
    return pred(ActorData::getActorData(actorType)->_14);
}

#endif
