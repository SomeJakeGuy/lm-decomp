#ifndef _PLAYER_INTERACTION_HPP
#define _PLAYER_INTERACTION_HPP

#include <JSystem/JGeometry/JGVec3.hpp>

enum PlayerInteractionType {
    /* 0x03 */ INTERACTION_ATTACK = 0x3,
    /* 0x04 */ INTERACTION_STOP = 0x4,
    /* 0x05 */ INTERACTION_FREE = 0x5,
    /* 0x06 */ INTERACTION_EVENT_PLAYER_STOP = 0x6,
    /* 0x07 */ INTERACTION_LOOK_AT = 0x7,

    /* 0x0B */ INTERACTION_SET_FORCE_MOVE = 0x0B,

    /* 0x0E */ INTERACTION_SET_HP = 0x0E,
    /* 0x0F */ INTERACTION_SET_HPMAX = 0x0F,

    /* 0x13 */ INTERACTION_UNK_GAS_EFFECT_13 = 0x13,
    /* 0x14 */ INTERACTION_SET_GHOST_RESET = 0x14,
    /* 0x15 */ INTERACTION_ITEM_GET = 0x15,

    /* 0x19 */ INTERACTION_SET_LUIGELT_ON = 0x19,
    /* 0x1A */ INTERACTION_SET_LUIGELT_OFF = 0x1A,
    /* 0x1B */ INTERACTION_SET_LLIGHT_ON = 0x1B,
    /* 0x1C */ INTERACTION_SET_LLIGHT_OFF = 0x1C,
    /* 0x1D */ INTERACTION_SET_HLIGHT_ON = 0x1D,
    /* 0x1E */ INTERACTION_SET_HLIGHT_OFF = 0x1E,
    /* 0x1F */ INTERACTION_SET_WEAPON_ON = 0x1F,
    /* 0x20 */ INTERACTION_SET_WEAPON_OFF = 0x20,
    /* 0x21 */ INTERACTION_KEY_GET = 0x21,

    /* 0x2E */ INTERACTION_ELEMENT_GAS_SPRAY = 0x2E,
    /* 0x30 */ INTERACTION_UNK_GAS_EFFECT_30 = 0x30,

    /* 0x36 */ INTERACTION_SET_NECK_OFF = 0x36,
    /* 0x37 */ INTERACTION_SET_NECK_ON = 0x37,

    /* 0x3F */ INTERACTION_SET_GAMEBOY_OFF = 0x3F,
    /* 0x40 */ INTERACTION_SET_GAMEBOY_ON = 0x40,
};

class PlayerInteractionInfo {
public:
    PlayerInteractionInfo();

    /* 0x000 */ s32 _0;
    /* 0x004 */ s32 _4;
    /* 0x008 */ s32 _8;
    /* 0x00C */ s32 _C;
    /* 0x010 */ s32 _10;
    /* 0x014 */ s32 mSenderID;
    /* 0x018 */ s32 _18;
    /* 0x01C */ bool _1C;
    /* 0x020 */ s32 _20;
    /* 0x024 */ s32 _24;
    /* 0x028 */ s32 mStopFrames;
    /* 0x02C */ JGeometry::TVec3f* mLookAtTarget;
    /* 0x030 */ s32 _30;
    /* 0x034 */ s32 _34;
    /* 0x038 */ s32 _38;
    /* 0x03C */ JGeometry::TVec3f* mForceMoveDest;
    /* 0x040 */ s32 mForceMoveFrames;
    /* 0x044 */ s32 _44;
    /* 0x048 */ s32 mHealth;
    /* 0x04C */ s32 mMaxHealth;
    /* 0x050 */ s32 _50;
    /* 0x054 */ f32 _54;
    /* 0x058 */ s32 _58;
    /* 0x05C */ s32 _5C;
    /* 0x060 */ s32 _60;
    /* 0x064 */ s32 _64;
    /* 0x068 */ s32 _68;
    /* 0x06C */ s32 _6C;
    /* 0x070 */ s32 _70;
    /* 0x074 */ s32 _74;
    /* 0x078 */ s32 _78;
    /* 0x07C */ s32 _7C;
    /* 0x080 */ s32 _80;
    /* 0x084 */ s32 _84;
    /* 0x088 */ u8 mOpenDoorNo;
    /* 0x08C */ s32 _8C;
    /* 0x090 */ s32 _90;
    /* 0x094 */ s32 _94;
    /* 0x098 */ s32 _98;
    /* 0x09C */ s32 _9C;
    /* 0x0A0 */ s32 _A0;
    /* 0x0A4 */ s32 _A4;
    /* 0x0A8 */ u8 _A8;
    /* 0x0AC */ s32 _AC;
    /* 0x0B0 */ s32 _B0;
    /* 0x0B4 */ JGeometry::TVec3f& _B4;
    /* 0x0B8 */ s32 _B8;
    /* 0x0BC */ JGeometry::TVec3f& _BC;
    /* 0x0C0 */ s32 _C0;
    /* 0x0C4 */ u8 _C4;
    /* 0x0C5 */ u8 _C5;
    /* 0x0C8 */ s32 _C8;
    /* 0x0CC */ s32 _CC;
    /* 0x0D0 */ s32 _D0;
    /* 0x0D4 */ s32 _D4;
    /* 0x0D8 */ f32 _D8;
    /* 0x0DC */ s32 _DC;
    /* 0x0E0 */ s32 _E0;
    /* 0x0E4 */ f32 _E4;
    /* 0x0E8 */ f32 _E8;
    /* 0x0EC */ s32 _EC;
    /* 0x0F0 */ s32 _F0;
    /* 0x0F4 */ f32 _F4;
    /* 0x0F8 */ f32 _F8;
    /* 0x0FC */ f32 _FC;
    /* 0x100 */ s32 _100;
    /* 0x104 */ s32 _104;
    /* 0x108 */ s32 _108;
};

JGeometry::TVec3f* getInteractionTargetPos(JGeometry::TVec3f*, s32);
s32 sendPlayerInteraction(s32, PlayerInteractionType, PlayerInteractionInfo*);

#endif
