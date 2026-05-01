#pragma once

#include "../scenes/scene_manager.h"
#include <memory>

class Game {
private:
    SceneManager sceneManager;

public:
    Game();
    void Run();
};