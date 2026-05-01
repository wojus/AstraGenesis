#pragma once

#include "scene.h"

class SceneManager;

class MapScene : public Scene {
private:
    SceneManager* sceneManager;

public:
    explicit MapScene(SceneManager* manager);
    void OnEnter() override;
    void OnExit() override;
    void HandleInput() override;
    void Update(float deltaTime) override;
    void Render() override;
};