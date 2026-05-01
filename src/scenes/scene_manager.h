#pragma once

#include "scene.h"
#include <memory>

class SceneManager {
private:
    std::unique_ptr<Scene> activeScene;

public:
    void SetScene(std::unique_ptr<Scene> nextScene);
    void HandleInput();
    void Update(float deltaTime);
    void Render();
    Scene* GetActiveScene();
};