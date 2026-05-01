#include "menu_scene.h"
#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "../../external/include/raygui.h"
#include "../styles/color_scheme.h"
#include <memory>
#include <vector>
#include <cstdlib>

MenuScene::MenuScene(SceneManager* manager) : sceneManager(*manager) {}

void MenuScene::OnEnter() {
    // Initialize menu state
    ApplyColorScheme();
    
    // Generate procedural starfield background
    stars.clear();
    for (int i = 0; i < 200; ++i) {
        stars.push_back({
            (float)(rand() % GetScreenWidth()),
            (float)(rand() % GetScreenHeight())
        });
    }
}

void MenuScene::OnExit() {
    // Cleanup menu state
}

void MenuScene::HandleInput() {
    if (IsKeyPressed(KEY_ENTER)) {
        // For now, just switch to a placeholder MapScene
        // In full implementation, this would create MapScene with ECS
        // sceneManager->SetScene(std::make_unique<MapScene>(sceneManager));
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        // Exit game
    }
}

void MenuScene::Update(float deltaTime) {
    // Menu animations or updates
}

void MenuScene::Render() {
    ClearBackground(BLACK);
    
    // Draw procedural starfield background
    for (const auto& star : stars) {
        DrawPixelV(star, WHITE);
    }
    
    // Tytuł jako etykieta
    GuiLabel((Rectangle){(float)(GetScreenWidth() / 2 - 100), (float)(GetScreenHeight() / 2 - 50), 200, 30}, "AstraGenesis");
    
    // Przycisk "Start"
    if (GuiButton((Rectangle){(float)(GetScreenWidth() / 2 - 100), (float)(GetScreenHeight() / 2), 200, 30}, "Start")) {
        // Akcja po kliknięciu: przełącz scenę
        // sceneManager->SetScene(std::make_unique<MapScene>(sceneManager));
    }
    
    // Przycisk "Exit"
    if (GuiButton((Rectangle){(float)(GetScreenWidth() / 2 - 100), (float)(GetScreenHeight() / 2 + 40), 200, 30}, "Exit")) {
        // Akcja po kliknięciu: wyjście z gry
        // CloseWindow();
    }
}