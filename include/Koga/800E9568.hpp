#ifndef KOGA_800E9568_HPP
#define KOGA_800E9568_HPP

#include <types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Sato/EnThought.hpp"


class EnThought;
class Character;
class Player;

namespace Koga {
    class CharacterEvent;
    class unkEnManager1;
    class ToolDataIter;

    enum EnCharacterState {
        /* 0 */ DEFAULT_CHARSTATE,
        /* 1 */ CHARSTATE_DEAD,
        /* 2 */ CHARSTATE_ALIVE,
    };

    class EnCharacterStatus {
        public:
            EnCharacterStatus() : mState(DEFAULT_CHARSTATE), mPoolIdx(0) {}
            EnCharacterStatus(const EnCharacterState& rState, s32& rPoolIndex) : mState(rState), mPoolIdx(rPoolIndex) {}

            bool operator==(const EnCharacterStatus& rOther) const {
                return mState == rOther.mState && mPoolIdx == rOther.mPoolIdx;
            }
            inline bool operator()(const unkEnManager1&) const;

            /* 0x0 */ EnCharacterState mState;
            /* 0x4 */ s32 mPoolIdx;
    };

    class unkEnManager1 {
        public:
            unkEnManager1();
            ~unkEnManager1();

            void fn_800E9A0C(EnThought*);
            bool fn_800E9A58(s32);
            void fn_800E9ACC();

            void fn_800E9B44();
            void fn_800E9B74();
            bool fn_800E9C38(const Koga::CharacterEvent&);

            bool fn_800E9C78();
            Character* getCharacter();
            void fn_800E9CDC(); // Something to do with invisible Character.
            void* fn_800E9F90();

            inline bool isAlive() const { return mStatus.mState == CHARSTATE_ALIVE; }
            inline EnThought* getEnThought() const { return _0; }
            inline void setStrategyState(u16 state) {
                _0->getStrategy()->setNextState(state);
            }

            /* 0x0 */ EnThought* _0;
            /* 0x4 */ EnCharacterStatus mStatus;
            /* 0xC */ u8 _C;
    };

    class unkEnManager1Wrapper {
        public:
            unkEnManager1Wrapper(unkEnManager1* pBegin, unkEnManager1* pEnd) : mBegin(pBegin), mEnd(pEnd) {}

            unkEnManager1* mBegin;
            unkEnManager1* mEnd;
    };

    class IsUnkEnManager1Alive {
        public:
            IsUnkEnManager1Alive(const ToolDataIter& rIter) : mIter(rIter) {}

            bool operator()(const unkEnManager1& rUnkEnManager) const {
                return rUnkEnManager.isAlive() && rUnkEnManager.getEnThought()->getToolDataIter().isSameRow(mIter);
            }

            static inline IsUnkEnManager1Alive isUnkEnMan1Alive(ToolDataIter iter) {
                return IsUnkEnManager1Alive(iter);
            }

        private:
            /* 0x0 */ Koga::ToolDataIter mIter;
    };
}

// Return types or argument types could be wrong.
Vec* fn_800E9568(s32);
s32 fn_800E9594(s32);
BOOL fn_800E95C0(s32, JGeometry::TVec3f*, u16*);
s32 fn_800E96B8(JGeometry::TVec3f*, JGeometry::TVec3f*, f32);
s32 fn_800E96E8(JGeometry::TVec3f*, JGeometry::TVec3f*);
s32 fn_800E971C(JGeometry::TVec3f*, JGeometry::TVec3f*);
Player* getPlayer(s32);
s32 fn_800E977C(s32, s32);
void fn_800E97B0(s32); // Kill some character or something like that
Character* getCharacterByCodeName(char*); // Gets something from ToolData by CodeName
Koga::unkEnManager1Wrapper fn_800E98E0(); // Returns the wrapper or something similar instead.
// Could be named like sendJMPMessage
bool fn_800E9914(const char* pCodeName, char* pMessage); //Probably some sort of static function
s32 fn_800E9948(const char*);
s32 fn_800E9974(const char*);
void fn_800E99A0();
void fn_800E9DC8();
bool fn_800E9E04(s32);
void fn_800E9E48();
void fn_800E9E8C();
void fn_800E9ED0();
void fn_800E9F08();
void fn_800E9F5C();
void fn_800E9F90();
void fn_800E9FCC();
void fn_800EA0A8();
bool fn_800EA0E0(Koga::unkEnManager1*);
bool fn_800EA134(void*, s32);
void fn_800EA174();

static inline Koga::unkEnManager1* nextAlive(Koga::unkEnManager1Wrapper* list, Koga::unkEnManager1* current) {
    current = current != nullptr ? current : list->mBegin;
    while (current != list->mEnd)
    {
        if (current->mStatus.mState == Koga::CHARSTATE_ALIVE && fn_800EA0E0(current)) break;
        current++;
    }
    return current;
}

#endif
