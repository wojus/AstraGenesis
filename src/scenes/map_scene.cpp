#include "map_scene.h"
#include "raylib.h"
#include <cstdlib>

MapScene::MapScene(SceneManager* manager) : sceneManager(manager) {}

void MapScene::OnEnter() {
    // Initialize map state, load ECS world, etc.
}

void MapScene::OnExit() {
    // Cleanup map state
}

void MapScene::HandleInput() {
    if (IsKeyPressed(KEY_ESCAPE)) {
        // Return to menu
        // sceneManager->SetScene(std::make_unique<MenuScene>(sceneManager));
    }
    // In full implementation, delegate to ECS controller
    // if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
    //     ecsController.QueueSelectEntity(GetMousePosition());
    // }
}

void MapScene::Update(float deltaTime) {
    // Update ECS systems
    // movementSystem.UpdateMovement(registry, deltaTime);
    // battleSystem.ResolveCombat(registry);
}

void MapScene::Render() {
    ClearBackground(BLACK);
    // Render starfield
    for (int i = 0; i < 100; i++) {
        DrawPixel(rand() % GetScreenWidth(), rand() % GetScreenHeight(), WHITE);
    }
    DrawText("Galaxy Map", 10, 10, 20, WHITE);
    DrawText("Press ESC to return to menu", 10, 40, 16, GRAY);
    // In full implementation, render ECS entities
    // worldRenderer.RenderGalaxy(registry);
}