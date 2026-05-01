#pragma once

#include "scene.h"
#include "raylib.h"
#include <vector>

class SceneManager;

class MenuScene : public Scene {
private:
    SceneManager& sceneManager;
    std::vector<Vector2> stars;

public:
    explicit MenuScene(SceneManager* manager);
    void OnEnter() override;
    void OnExit() override;
    void HandleInput() override;
    void Update(float deltaTime) override;
    void Render() override;
};