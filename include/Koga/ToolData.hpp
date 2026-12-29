#ifndef TOOL_DATA_HPP
#define TOOL_DATA_HPP

#include <types.h>
#include <JSystem/JORReflexible.hpp>
#include <JSystem/JGeometry/JGVec3.hpp>

// Very similar to https://github.com/doldecomp/sms/blob/main/include/MarioUtil/ToolData.hpp
// But searchItemInfo() isn't inlined here, and there are more getValue*() variants.

namespace Koga {
    class ToolData : public JORReflexible {
    public:
        struct JMapItem {
            u32 mHash;     // 0x0
            u32 mMask;     // 0x4
            u16 mOffsData; // 0x8
            u8 mShift;     // 0xA
            u8 mType;      // 0xB
        };

        struct JMapData {
            const JMapItem *getItem(u32 i) const {
                return &mItems[i];
            }

            inline const void* getDataPointer(const JMapItem* pField, s32 entryIdx) const {
                return reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + mDataOffset +
                    (entryIdx * mEntrySize) + pField->mOffsData);
            }

            // Sometimes used when Devs needed to read several fields of one entry.
            inline const u8* getEntry(s32 entryIdx) const {
                return reinterpret_cast<const u8*>(this) + mDataOffset + entryIdx * mEntrySize;
            }

            inline const u16& getItemOffset(s32 fieldIdx) const {
                return mItems[fieldIdx].mOffsData;
            }

            template<typename T>
            inline T getEntryRaw(const u8* pEntry, s32 fieldIdx) const {
                return *reinterpret_cast<const T*>(pEntry + getItemOffset(fieldIdx));
            }

            template<typename T>
            inline T getEntryUnsigned(const u8* pEntry, s32 fieldIdx) const {
                const JMapItem* pField = &mItems[fieldIdx];
                return (*reinterpret_cast<const T*>(pEntry + pField->mOffsData) & pField->mMask) >> pField->mShift;
            }

            inline bool getBoolValue(const u8* pEntry, s32 fieldIdx) const {
                const JMapItem* pField = &mItems[fieldIdx];
                u32 entryOffset = *reinterpret_cast<const u32*>(pEntry + pField->mOffsData);
                return entryOffset & pField->mMask;
            }

            inline const char* getStringValue(const u8* pEntry, s32 fieldIdx) const {
                return reinterpret_cast<const char*>(pEntry + getItemOffset(fieldIdx));
            }

            s32 mNumEntries;         // 0x0
            s32 mNumFields;          // 0x4
            s32 mDataOffset;         // 0x8
            u32 mEntrySize;          // 0xC
            const JMapItem mItems[]; // 0x10
        };

        ToolData();
        virtual ~ToolData();

        #define JMAP_VALUE_TYPE_LONG       0
        #define JMAP_VALUE_TYPE_STRING     1
        #define JMAP_VALUE_TYPE_FLOAT      2
        #define JMAP_VALUE_TYPE_LONG_2     3
        #define JMAP_VALUE_TYPE_SHORT      4
        #define JMAP_VALUE_TYPE_BYTE       5
        #define JMAP_VALUE_TYPE_STRING_PTR 6
        #define JMAP_VALUE_TYPE_NULL       7

        inline const JMapData* getJMapData() {
            return mData;
        }

        inline void setJMapData(JMapData* pData) {
            mData = pData;
        }

        inline bool isValid() const {
            return mData != nullptr;
        }

        inline bool operator==(const ToolData& rOther) const {
            return mData == rOther.mData;
        }

        inline s32 getDataEntryNum() {
            return mData->mNumEntries;
        }

        inline s32 getDataFieldNum() {
            return mData->mNumFields;
        }

        template<typename T>
        inline T getUnsignedValue(s32 entryIndex, s32 fieldIndex) const {
            const JMapItem* pField = &mData->mItems[fieldIndex];
            T value = *reinterpret_cast<const T*>(reinterpret_cast<const u8*>(mData) + mData->mDataOffset +
                (entryIndex * mData->mEntrySize) + pField->mOffsData);
            return (value & pField->mMask) >> pField->mShift;
        }

        template<typename T>
        inline const T getRawValue(s32 entryIndex, s32 fieldIndex) const {
            return *reinterpret_cast<const T*>(mData->getDataPointer(&mData->mItems[fieldIndex], entryIndex));
        }

        template<typename T>
        inline const T getRawValueByEntry(s32 entryIndex, s32 fieldIndex) const {
            const JMapData* pMap = mData;
            return pMap->getEntryRaw<T>(pMap->getEntry(entryIndex), fieldIndex);
        }

        inline const char* getStringValue(s32 entryIndex, s32 fieldIndex) const {
            return reinterpret_cast<const char*>(mData->getDataPointer(&mData->mItems[fieldIndex], entryIndex));
        }

        inline const bool getBoolValue(s32 entryIndex, s32 fieldIndex) const {
            const JMapItem* pField = &mData->mItems[fieldIndex];
            u32 entryOffset = entryIndex * mData->mEntrySize;
            u32 value = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(mData) + mData->mDataOffset +
                entryOffset + pField->mOffsData);
            return value & pField->mMask;
        }

        BOOL attach(const JMapData*);
        void reset();
        bool getValue(s32, const char*, u32*) const;
        bool getValue(s32, const char*, s32*) const;
        bool getValue(s32, const char*, u8*) const;
        bool getValue(s32, const char*, f32*) const;
        bool getValue(s32, const char*, const char**) const;
        s32 searchItemInfo(const char*) const;
        s32 findEntryByValue(s32, const u32, s32);
        s32 findEntryByValue(s32, const char*, s32);

    private:
        /* 0x04 */ const JMapData* mData;

        inline u32 hashString(const char* key) const
        {
            u32 stringHash = 0;
            char current_char;

            while ((current_char = *key) != 0) {
                key++;
                stringHash = (current_char + (stringHash << 8)) % 0x1FFFFD9;
            }
            return stringHash;
        }
    };

    class ToolDataIter {
        public: 
            inline ToolDataIter() {}
            inline ToolDataIter(Koga::ToolData* pData, s32 entryIndex) {
                mToolData = pData;
                mEntryIndex = entryIndex;
            }
            ToolDataIter(const ToolDataIter*);

            inline ToolDataIter* getPtr() { return this; }

            inline Koga::ToolData* getToolData() { return mToolData; }
            inline void setToolData(Koga::ToolData* pData) { mToolData = pData; }
            inline s32 getEntryIndex() { return mEntryIndex; }
            inline void setEntryIndex(s32 entryIndex) { mEntryIndex = entryIndex; }

            inline void reset() {
                mToolData = nullptr;
                mEntryIndex = -1;
            }

            inline bool isValid() const {
                return mToolData != nullptr && mEntryIndex >= 0;
            }
            static inline bool isValid(Koga::ToolData* pData, s32 entryIdx) {
                return pData != nullptr && entryIdx >= 0;
            }

            // TODO looks to be fn_800EA510, but unsure.
            bool operator==(const ToolDataIter&) const;

            inline bool isSameRow(const ToolDataIter& rOther) const {
                return mEntryIndex == rOther.mEntryIndex &&
                    mToolData != nullptr && rOther.mToolData != nullptr &&
                    *mToolData == *rOther.mToolData;
            }

            inline bool operator!=(const ToolDataIter& rOther) const { 
                return !(*this == rOther); 
            }

            inline const char* getStringValue(const char* pKey) {
                const char* strOut = nullptr;
                if (isValid()) {
                    mToolData->getValue(mEntryIndex, pKey, &strOut);
                }

                return strOut;
            }

            template<typename T>
            inline bool getValueUnchecked(const char* pKey, T* out) const {
                return mToolData->getValue(mEntryIndex, pKey, out);
            }

            template<typename T>
            static inline bool getValue(ToolDataIter* pIter, const char* pKey, T* out) {
                Koga::ToolData* pData = pIter->mToolData;
                s32 entryIdx = pIter->mEntryIndex;
                return isValid(pData, entryIdx) && pData->getValue(entryIdx, pKey, out);
            }

            /* 0x0 */ Koga::ToolData* mToolData;
            /* 0x4 */ s32 mEntryIndex;
    };

    // Used to compare different ToolDataIters, operator() will be defined in various TUs.
    template<class T>
    class IsRow {
        public:
            IsRow(const ToolDataIter& rIter) : mIter(rIter) {}
            bool operator()(const T& rElem) const;

        private:
            /* 0x0 */ ToolDataIter mIter;
    };
}

#endif
