#ifndef  PLAYER_HPP
#define PLAYER_HPP

#include "Unsorted/PlayerInteraction.hpp"
#include "Unsorted/Character.hpp"

class Player : public Character {
public:
    Player();

    s32 receiveInteraction(PlayerInteractionType type, PlayerInteractionInfo* pInteractionInfo);
};

#endif
