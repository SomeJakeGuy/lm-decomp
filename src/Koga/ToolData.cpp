#include "Koga/ToolData.hpp"

namespace Koga {

    ToolData::ToolData() {
        mData = nullptr;
    }

    ToolData::~ToolData() {
    }

    BOOL ToolData::attach(const JMapData* data) {
        if (data == nullptr) {
            return FALSE;
        }
        mData = data;
        return TRUE;
    }

    void ToolData::reset() {
        mData = nullptr;
    }

    bool ToolData::getValue(s32 entryIndex, const char* key, u32* valueOut) const {
        s32 itemIndex = searchItemInfo(key);
        if (itemIndex < 0) {
            return FALSE;
        }

        *valueOut = getUnsignedValue<u32>(entryIndex, itemIndex);
        return TRUE;
    }

    bool ToolData::getValue(s32 entryIndex, const char* key, s32* valueOut) const {
        s32 itemIndex = searchItemInfo(key);
        if (itemIndex < 0) {
            return FALSE;
        }

        s32 value = getRawValue<s32>(entryIndex, itemIndex);
        *valueOut = value;
        return TRUE;
    }

    bool ToolData::getValue(s32 entryIndex, const char* key, u8* valueOut) const {
        s32 itemIndex = searchItemInfo(key);
        if (itemIndex < 0) {
            return FALSE;
        }

        *valueOut = getBoolValue(entryIndex, itemIndex);
        return TRUE;
    }

    bool ToolData::getValue(s32 entryIndex, const char* key, const char** valueOut) const {
        s32 itemIndex = searchItemInfo(key);
        if (itemIndex < 0) {
            return FALSE;
        }

        *valueOut = getStringValue(entryIndex, itemIndex);
        return TRUE;
    }

    bool ToolData::getValue(s32 entryIndex, const char* key, f32* valueOut) const {
        s32 itemIndex = searchItemInfo(key);
        if (itemIndex < 0) {
            return FALSE;
        }

        *valueOut = getRawValue<f32>(entryIndex, itemIndex);
        return TRUE;
    }

    s32 ToolData::searchItemInfo(const char* key) const {
        s32 nFields = mData->mNumFields;
        u32 hash = hashString(key);

        for (s32 i = 0; i < nFields; ++i) {
            if (hash == mData->mItems[i].mHash) {
                return i;
            }
        }

        return -1;
    }

    s32 ToolData::findEntryByValue(s32 fieldIndex, const u32 expectedValue, s32 entryIndex) {
        s32 currIndex = entryIndex;
        s32 maxIndex = mData->mNumEntries;

        while (currIndex < maxIndex) {
            u32 currVal = getUnsignedValue<u32>(currIndex, fieldIndex);

            if (currVal == expectedValue) {
                return currIndex;
            }

            currIndex++;
        }

        return -1;
    }

    s32 ToolData::findEntryByValue(s32 fieldIndex, const char* cmpStr, s32 entryIndex) {
        while (entryIndex < mData->mNumEntries) {
            const char* currStr = getStringValue(entryIndex, fieldIndex);
            if (strcmp(currStr, cmpStr) == 0) {
                return entryIndex;
            }
            entryIndex++;
        }

        return -1;
    }
}
