#include <algorithm>
#include <string.h>

#include "Koga/800E9568.hpp"
#include "Koga/EnManager.hpp"
#include "Koga/EnTypesManager.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Koga/ToolData.hpp"
#include "Sato/EnThought.hpp"
#include "Unsorted/ActorData.hpp"
#include "System/MathUtils.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "Koga/ItemTableManager.hpp"
#include "Kawamoto/KtHata.hpp"
#include "Koga/Find.hpp"


static const u32 sSpecialItems[] = {
    ACTOR_MLETTER, ACTOR_MCAP, ACTOR_MSHOES,
    ACTOR_MGLOVE, ACTOR_MSTAR, ACTOR_ELFFST,
    ACTOR_ELIFST, ACTOR_ELWFST
};

struct TableSwap {
    s32 mTableId;
    s32 mLowHealthTableId;
};

static const TableSwap sLowHealthTables[] = { 
    {2, 12}, 
    {3, 13}
};

namespace Koga {
    template<>
    inline bool IsMatch<TableSwap, s32>::operator()(const TableSwap& rSwap) const {
        return rSwap.mTableId == mKey;
    }

    ItemTable::ItemTable(const char* pTableName) : mToolData(GameModeUtil::getJmpResource(pTableName)) {}

    TreasureTable::TreasureTable() : ItemTable("treasuretable") {}

    ItemAppearTable::ItemAppearTable() : ItemTable("itemappeartable") {}
    
    ItemInfoTable::ItemInfoTable() : ItemTable("iteminfotable") {}

    ItemFishingTable::ItemFishingTable() : ItemTable("itemfishingtable") {}

    s32 TreasureTable::findRoom(u8 roomNo) const {
        return mToolData->findEntryByValue(mToolData->searchItemInfo("room"), roomNo, 0);
    }

    s32 ItemFishingTable::getFieldIndexFromStart(s32 fieldIdx, s32 startIdx) const { 
        s32 fieldCount = mToolData->getDataFieldNum();
        s32 column = fieldIdx;
        if (startIdx <= fieldCount) {
            if (startIdx <= fieldIdx) {
                column -= startIdx;
                column %= fieldCount - startIdx;
                column += startIdx;
            } 
        } else if (fieldCount <= fieldIdx) {
            column = fieldCount - 1;
        }

        return column;
    }

    const char* ItemFishingTable::getItemName(s32 entryIdx, s32 fieldIdx) {
        return mToolData->getStringValue(entryIdx, fieldIdx);
    }

    s32 ItemInfoTable::findItem(const char* pItemName) const {
        return mToolData->findEntryByValue(mToolData->searchItemInfo("name"), pItemName, 0);
    }

    ToolDataIter TreasureTable::getTreasure(u32 roomNo) {
        if (roomNo == -1) {
            return ToolDataIter(nullptr, -1);
        }

        TreasureTable treasureTable;
        if (!treasureTable.isValid()) {
            return ToolDataIter(nullptr, -1);
        }

        s32 entryIdx = treasureTable.findRoom(roomNo);
        if (entryIdx == -1) {
            return ToolDataIter(nullptr, -1);
        }

        return ToolDataIter(treasureTable.mToolData, entryIdx);
    }
}

void EnThought::fn_800E83A0() {
    s32 itemId = getDropItemId();

    // _900 has something else we need to check against, cannot continue without more details
    if (_900 && itemId == 3) {
        Koga::ItemInfo item("sheart");
        item.fn_800E8EF4(getCharacter()->mPosition, nullptr);
    } else {
        Koga::ItemInfo item = Koga::ItemAppearTable::getRandomItem(itemId);
        item.fn_800E8EF4(getCharacter()->mPosition, nullptr);
    }
}

s32 EnThought::getDropItemId() {
    Koga::ToolDataIter iter = getToolDataIter();
    Koga::ToolData* pData = iter.mToolData;
    s32 idx = iter.mEntryIndex;
    u32 itemNum = 0;

    if (Koga::ToolDataIter::isValid(pData, idx) && iter.getValueUnchecked("item_table", &itemNum) && itemNum != 0) {
        return itemNum;
    }

    return Koga::EnTypesManager::getEnemyNormalItemTblId(getCharacter()->getActorType());
}

namespace Koga {
    ItemInfo ItemAppearTable::getRandomItem(s32 tableId) {
        ItemAppearTable itemAppear;
        if (!itemAppear.isValid()) {
            return ItemInfo(ToolDataIter(nullptr, -1));
        }

        s32 entryIdx = getTableForHealth(tableId);
        if (itemAppear.mToolData->getDataEntryNum() <= entryIdx) {
            return ItemInfo(ToolDataIter(nullptr, -1));
        }

        u32 fieldCount = itemAppear.mToolData->getDataFieldNum();
        return ItemInfo(itemAppear.mToolData->getStringValue(entryIdx, randomIntBelow(fieldCount)));
    }

    s32 ItemAppearTable::getTableForHealth(s32 tableId) {
        if (fn_800AD39C(0)->mHealth > 30) {
            return tableId;
        }

        const TableSwap* pSwap = std::find_if(&sLowHealthTables[0], &sLowHealthTables[2], IsMatch<TableSwap, s32>(tableId));
        if (pSwap == &sLowHealthTables[2]) {
            return tableId;
        }

        return pSwap->mLowHealthTableId;
    }

    ItemInfo ItemFishingTable::getItem(s32 entryIdx, s32 fieldIdx, s32 startIdx) {
        ItemFishingTable itemFishing;

        if (!itemFishing.isValid()) {
            return ItemInfo(ToolDataIter(nullptr, -1));
        }

        if (itemFishing.mToolData->getDataEntryNum() <= entryIdx) {
            return ItemInfo(ToolDataIter(nullptr, -1));
        }

        s32 column = itemFishing.getFieldIndexFromStart(fieldIdx, startIdx);
        const char* itemName = itemFishing.getItemName(entryIdx, column);
        if (strcmp(itemName, "-") == 0) {
            return ItemInfo(ToolDataIter(nullptr, -1));
        }

        return ItemInfo(itemName);
    }

    void ItemAppearTable::fn_800E87B0(bool* param_1, s32 entryIdx) {
        ItemAppearTable itemAppear;
        if (!itemAppear.isValid()) {
            return;
        }

        ToolData* pData = itemAppear.mToolData;
        s32 numFields = pData->getDataFieldNum();
        for (s32 i = 0; i < numFields; i++) {
            const char* itemName = pData->getStringValue(entryIdx, i);
            ItemInfo item(itemName);

            if (!item.isNothing() && !item.isMoney()) {
                s32 actorType = item.getActorType();
                if (actorType >= 0) {
                    param_1[ActorData::getModelID(actorType)] = true;
                }
            }
        }
    }

    void TreasureTable::fn_800E8880(bool* param_1, u32 roomNo) {
        ToolDataIter treasure = getTreasure(roomNo);

        if (!ToolDataIter::isValid(treasure.mToolData, treasure.mEntryIndex)) {
            return;
        }

        const char* other = "";
        treasure.getValueUnchecked("other", &other);
        ItemInfo item(other);
        item.fn_800E8E0C(param_1);
    }

    ItemInfo::ItemInfo(const ToolDataIter& rIter) {
        setToolData(rIter.mToolData);
        setEntryIndex(rIter.mEntryIndex);
    }

    ItemInfo::ItemInfo(const char* pName) {
        ItemInfoTable itemInfo;
        s32 entryIdx = itemInfo.findItem(pName);

        ToolDataIter row;
        if (entryIdx == -1) {
            row.reset();
        } else {
            row.setToolData(itemInfo.mToolData);
            row.setEntryIndex(entryIdx);
        }

        setToolData(row.getToolData());
        setEntryIndex(row.getEntryIndex());
    }

    const char* ItemInfo::getName() {
        const char* pName = nullptr;
        if (isValid()) {
            getValueUnchecked("name", &pName);
        }

        return pName;
    }

    void ItemInfo::fn_800E8E0C(bool* param_1) {
        if (!isNothing() && !isMoney()) {
            s32 actorType = getActorType();
            if (actorType >= 0) {
                param_1[ActorData::getModelID(actorType)] = true;
            }
        }
    }

    s32 ItemInfo::getActorType() {
        const char* pActorName = getStringValue("character_name");
        return pActorName == nullptr ? -1 : EnTypesManager::getActorIndex(pActorName);
    }

    bool ItemInfo::isNothing() {
        return !isValid() || strcmp(getName(), "nothing") == 0;
    }

    bool ItemInfo::isMoney() {
        return isValid() && strcmp(getName(), "money") == 0;
    }

    bool ItemInfo::fn_800E9290() {
        if (fn_800E9464()) {
            return true;
        }

        return isInList(&sSpecialItems[0], &sSpecialItems[8], getActorType());
    }

    bool ItemInfo::fn_800E9358(s32 playerID) {
        if (fn_800E9464()) {
            u32 doorNo;
            if (getValueUnchecked("OpenDoorNo", &doorNo) && fn_800AD39C(playerID)->mKeysHeld->isFlagOn(static_cast<u8>(doorNo))) {
                return true;
            }
        } else {
            s32 actorType = getActorType();
            if (EnManager::fn_800E4A04(actorType)) {
                return true;
            }
        }

        return false;
    }

    bool ItemInfo::fn_800E9464() {
        if (isNothing()){
            return false;
        }

        return fn_800EA0A8(getActorType());
    }
}
