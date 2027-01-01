#ifndef ITEM_TABLE_MANAGER_HPP
#define ITEM_TABLE_MANAGER_HPP

#include <types.h>
#include <JSystem/JGeometry/JGVec3.hpp>

#include "Koga/ToolData.hpp"


class EnThought;

namespace Koga {
    class ItemInfo : public Koga::ToolDataIter {
        public:
            ItemInfo(const Koga::ToolDataIter&);
            ItemInfo(const char* pName);

            const char* getName();
            void fn_800E8E0C(bool*);
            s32 getActorType();
            // Maybe spawns the item? At the very least dynamic casts to EnItem
            s32 fn_800E8EF4(const JGeometry::TVec3f& rPost, JGeometry::TVec3f* pVelocity);

            bool isNothing();
            bool isMoney();
            bool fn_800E9290();
            bool fn_800E9358(s32 playerID);
            bool fn_800E9464();
    };

    class ItemTable {
        public:
            inline ItemTable(const char* pTableName);

            bool isValid() const { return mToolData != nullptr; }

            ToolData* mToolData;
    };

    class TreasureTable : ItemTable {
        public:
            inline TreasureTable();
            
            static ToolDataIter getTreasure(u32 roomNo);
            static void fn_800E8880(bool*, u32);

            inline s32 findRoom(u8 roomNo) const;
    };

    class ItemAppearTable : public ItemTable {
        public:
            inline ItemAppearTable();

            static ItemInfo getRandomItem(s32 tableId);
            static void fn_800E87B0(bool*, s32);

        private:
            static s32 getTableForHealth(s32);
    };

    class ItemFishingTable : public ItemTable {
        public:
            inline ItemFishingTable();

            static ItemInfo getItem (s32 entryIdx, s32 fieldIdx, s32 startIdx);

            inline s32 getFieldIndexFromStart(s32 fieldIdx, s32 startIdx) const;
            inline const char* getItemName(s32 entryIdx, s32 fieldIdx);
    };

    class ItemInfoTable : public ItemTable {
        public:
            inline ItemInfoTable();

            inline s32 findItem(const char* pItemName) const;
    };

    s32 fn_800E8904(s32, JGeometry::TVec3f&, JGeometry::TVec3f*);
    s32 fn_800E9548(s32);
}


#endif
