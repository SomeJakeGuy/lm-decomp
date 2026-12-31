#ifndef PLAYER_STATUS_HPP
#define PLAYER_STATUS_HPP

#include <dolphin/mtx.h>
#include <dolphin/types.h>

#include "Sato/EnThought.hpp"


class MoveObj;
class KtHata;

struct PlayerStatusUnk44 {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ f32 _20;
    /* 0x24 */ u8 _24[0x2C - 0x24];
    /* 0x2C */ f32 _2C;
};

// Lives inside Player at 0x80C, fn_800B1B34 is probably the Player getter for it
class PlayerStatus {
    public:
        PlayerStatus(); // Probably fn_800B84E4?    

        /* 0x000 */ Vec* mPos;
        /* 0x004 */ Vec* mVel;
        /* 0x008 */ f32 mSpeed;
        /* 0x00C */ void* _0C;
        /* 0x010 */ void* _10;
        /* 0x014 */ u16 _14;
        /* 0x018 */ u32 mActorId;
        /* 0x01C */ u32 _1C;
        /* 0x020 */ u32 _20;
        /* 0x024 */ u32 _24;
        /* 0x028 */ u8 _28;
        /* 0x02C */ u32 _2C;
        /* 0x030 */ EnThought* _30;
        /* 0x034 */ Vec* _34;
        /* 0x038 */ Vec* _38;
        /* 0x03C */ f32 _3C;
        /* 0x040 */ f32 _40;
        /* 0x044 */ PlayerStatusUnk44* _44;
        /* 0x048 */ s16 mHealth;
        /* 0x04A */ s16 mMaxHealth;
        /* 0x04C */ s16 _4C;
        /* 0x04E */ s16 _4E;
        /* 0x050 */ s16 _50;
        /* 0x052 */ s16 _52;
        /* 0x054 */ u8 _54;
        /* 0x055 */ u8 _55;
        /* 0x056 */ u8 _56;
        /* 0x057 */ u8 _57;
        /* 0x058 */ u8 _58[0x4];
        /* 0x05C */ KtHata* mDoorsOpened; // Or Keys Held
        /* 0x060 */ KtHata* _60;
        /* 0x064 */ KtHata* _64;
        /* 0x068 */ KtHata* _68;
        /* 0x06C */ KtHata* _6C;
        /* 0x070 */ u8 _70[0x4];
        /* 0x074 */ u32 mBoosCaptured;
        /* 0x078 */ u8 _78[0x94 - 0x78];
        /* 0x094 */ s32 _94;
        /* 0x098 */ Vec* _98;
        /* 0x098 */ Vec* _9C;
        /* 0x0A0 */ void* _A0;
        /* 0x0A4 */ f32 _A4;
        /* 0x0A8 */ void* _A8;
        /* 0x0AC */ u8 _AC[0xBD - 0xAC];
        /* 0x0BD */ u8 _BD;
        /* 0x0BE */ u8 _BE[0x6C0 - 0xBE];
        /* 0x6C0 */ u32 mGhostsCaptured;
        /* 0x6C4 */ u8 _6C4[0x709 - 0x6C4];
        /* 0x709 */ u8 _709; 
        /* 0x70A */ u8 _70A;
        /* 0x70B */ u8 _70B; 
        /* 0x70C */ u8 _70C[0x718 - 0x70C];
        /* 0x718 */ f32 _718;
        /* 0x718 */ void* _71C;
        /* 0x720 */ bool _720;
        /* 0x722 */ u16 _722;

        Vec* getVel() { return mVel; }
};

PlayerStatus* fn_800AD39C(s32 playerID);

#endif
