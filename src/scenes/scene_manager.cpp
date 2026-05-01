#include "scene_manager.h"

void SceneManager::SetScene(std::unique_ptr<Scene> nextScene) {
    if (activeScene) {
        activeScene->OnExit();
    }
    activeScene = std::move(nextScene);
    if (activeScene) {
        activeScene->OnEnter();
    }
}

void SceneManager::HandleInput() {
    if (activeScene) {
        activeScene->HandleInput();
    }
}

void SceneManager::Update(float deltaTime) {
    if (activeScene) {
        activeScene->Update(deltaTime);
    }
}

void SceneManager::Render() {
    if (activeScene) {
        activeScene->Render();
    }
}

Scene* SceneManager::GetActiveScene() {
    return activeScene.get();
}