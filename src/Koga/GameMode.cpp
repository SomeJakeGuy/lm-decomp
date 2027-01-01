#include "Koga/GameMode.hpp"
#include "macros.h"

dummy_float_data()

namespace Koga {
    GameMode* GameModeBase::sCurrentGameMode = nullptr;
    int GameModeBase::sGameModeCount = 0;

    GameMode::GameMode() { }
    GameMode::~GameMode() { }

    void GameMode::init() { }
    void GameMode::loadEnemyInfo() { }
    void GameMode::vt_14() { }
    void GameMode::draw() { }

    GameModeBase::GameModeBase() {
        incrementGameModeCount();
    }

    void GameModeBase::incrementGameModeCount() {
        GameModeBase::sGameModeCount += 1;
    }
}
