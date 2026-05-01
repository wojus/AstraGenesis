#include "game.h"
#include "../scenes/menu_scene.h"
#include "raylib.h"

Game::Game() {
    // Start with menu scene
    sceneManager.SetScene(std::make_unique<MenuScene>(&sceneManager));
}

void Game::Run() {
    while (!WindowShouldClose()) {
        sceneManager.HandleInput();
        sceneManager.Update(GetFrameTime());
        BeginDrawing();
        sceneManager.Render();
        EndDrawing();
    }
}