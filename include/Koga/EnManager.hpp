#ifndef EN_MANAGER_HPP
#define EN_MANAGER_HPP

#include <types.h>
#include <JSystem/JGeometry/JGVec3.hpp>
#include <JSystem/JORReflexible.hpp>

#include "Koga/Find.hpp"
#include "Koga/Message.hpp"
#include "Koga/800E9568.hpp"
#include "Koga/ToolData.hpp"
#include "MR/Array.hpp"

#define MAX_ENEMIES 128

class EnemyStrategy;
class EnThought;
class JKRArchive;
class Player;

namespace Koga {
    class EnTypesManager;
    class CharacterEvent;

    class PlayerSpawnPoint {
    public:
        void init(Vec*, ToolData*, s32);
        void fn_800E616C(Vec*);

        /* 0x00 */ s32 mCharacterID;
        /* 0x04 */ ToolData* mCharacterInfo;
        /* 0x08 */ s32 mCharacterInfoIdx;
        /* 0x0C */ Vec mPosition;
        /* 0x18 */ u32 _18;
    };

    class unkEnManager2 : public ToolDataIter {
    public:
        unkEnManager2();
        unkEnManager2(const ToolDataIter&);

        u32 fn_800E601C();
        const char* getCreateName();
        ToolDataIter getToolDataIter();

        inline s32 getActorType() const { return mActorType; }
        inline void setToolDataIter(ToolData* pData, s32 entryIdx) {
            mToolData = pData;
            mEntryIndex = entryIdx;
        }

        /* 0x8 */ s32 mActorType;
    };
}


// This seems to have its own copy for some reason, otherwise out-of lines emit themselves in ObjDiff
namespace MR {
    template<>
    class AssignableArray<Koga::unkEnManager2, MAX_ENEMIES> {
        public:
            AssignableArray();
            ~AssignableArray();

            void resetSize() { mArraySize = 0; }
            Koga::unkEnManager2* getFirstMember() { return &mArr[0]; }
            Koga::unkEnManager2* getLastMember() { return &mArr[mArraySize]; }

            void addMember(const Koga::unkEnManager2&);
            Koga::unkEnManager2* eraseMember(Koga::unkEnManager2*);
        private:
            /* 0x00 */ Koga::unkEnManager2 mArr[MAX_ENEMIES];
            /* (0x4 * S) + 4 */ s32 mArraySize;
    };
}

namespace Koga {
    class EnManager : public JORReflexible, public MessageReceiver {
        public:
            EnManager();
            /* 0x08 */ virtual ~EnManager();

            void loadCharacterInfo(JKRArchive*);
            void fn_800E46C0(); // Needs more functions decompiled

            // Gets called by JmpMessageSender, also seems to create CharacterEvents to active slots?
            void fn_800E4800(char*); // Could also be some buffer/array
            static bool fn_800E4A04(s32);

            /* 0x0C */ virtual bool vt_0C(ToolDataIter* pIter); // Something with ItemInfo/OpenDoorNo, could be spawning an enemy?
            /* 0x10 */ virtual bool vt_10(ToolDataIter* pIter); // My guess is the opposite, despawning?
            /* 0x14 */ virtual bool vt_14(ToolDataIter* pIter, char* pMessage); // Something with Luigi name and setting enemy strategy state?

            void fn_800E52BC(ToolData*);
            u32 findLuigiAppearIndex(ToolData* pCharacterInfo, u32 expectedPoint);
            ToolDataIter fn_800E5488(s32 expectedPoint);

            Vec* fn_800E5564(s32);
            u32 fn_800E55AC(s32);
            s32 fn_800E55F0(s32); // Gets _0 member from AppearSlot
            Player* getPlayer(s32);
            MoveObj* fn_800E5634(s32); // Helper function to get a player object from fn_80069130 (by taking in _E08[param_1]._0?)

            s32 fn_800E5660(JGeometry::TVec3f*, JGeometry::TVec3f*, f32);
            s32 fn_800E56E4(JGeometry::TVec3f*, JGeometry::TVec3f*);
            s32 fn_800E5784(JGeometry::TVec3f*, JGeometry::TVec3f*);

            s32 fn_800E5868(s32, s32);
            unkEnManager1* fn_800E58D4(u32 actorType, ToolData* pData, s32 entryIdx); // Needs more decompilation
            void fn_800E59D4(s32 characterID);
            unkEnManager1Wrapper fn_800E5A00();
            EnThought* fn_800E5A14(s32);
            EnThought* fn_800E5A80(s32); // Requires some lbl to be decompiled: lbl_803D7004
            void fn_800E5ABC(s32);
            void fn_800E5AE8(); // Requires some lbl to be decompiled: lbl_80363BF8
            BOOL fn_800E5B88();
            s32 fn_800E5BF8(const char*); // I think this depends on MoveObj, which probably need more details from here.
            s32 fn_800E5D18(const char*); // Requires some lbl to be decompiled: lbl_80363B88
            static s32 fn_800E5E60(s32);
            void fn_800E5E78(const char*);

            static inline IsMatch<unkEnManager1, ToolDataIter> isRowAlive(ToolDataIter iter);
            static inline bool isLuige(const ToolDataIter& rIter);
            static inline bool isDoorOpened(const ToolDataIter& rIter);
            static inline bool isSomeCheck(s32 actorId, const ToolDataIter& rIter);
            static inline bool isAppearFailed(const ToolDataIter& rIter);
            static inline bool hasCreateName(const ToolDataIter& rIter);
            static inline EnCharacterStatus makeCharStatus(EnCharacterState state, s32 poolIdx);
            static inline s32 findLuigeRow(ToolData* pCharacterInfo, s32 startIdx);

            /* 0x004 */ MR::FixedArray<unkEnManager1, MAX_ENEMIES> _4;
            /* 0x804 */ MR::AssignableArray<unkEnManager2, MAX_ENEMIES> _804;
            /* 0xE08 */ PlayerSpawnPoint mPlayerSpawns[2];
            /* 0xE40 */ ToolData* mCharacterInfo;
            /* 0xE44 */ u8 _E44;
    };
};

#endif
