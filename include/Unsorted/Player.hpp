#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Unsorted/PlayerInteraction.hpp"
#include "Unsorted/Character.hpp"

class KtHata;

// 0x13A4 large per function fn_80068F04
class Player : public Character {
public:
    Player();

    s32 receiveInteraction(PlayerInteractionType type, PlayerInteractionInfo* pInteractionInfo);

    // Ignoring the other fields for the second
    /* 0x790 */ u8 _790[0x7F8 - 0x790];
    /* 0x7F8 */ KtHata* _7F8;
    /* 0x7FC */ KtHata* _7FC;
    /* 0x800 */ KtHata* _800;
    /* 0x804 */ KtHata* _804;
    /* 0x808 */ KtHata* _808;
};

#endif
