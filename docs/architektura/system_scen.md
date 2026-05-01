# System scen

## Cel
System scen porządkuje przepływ gry między ekranami i trybami działania. Sceny odpowiadają za lokalny stan widoku oraz delegowanie zdarzeń do ECS, ale nie przejmują logiki domenowej świata.

## Zasady
- `SceneManager` jest jedynym właścicielem aktywnej sceny.
- `Scene` definiuje wspólny kontrakt życia sceny.
- `MapScene` nie modyfikuje danych gry bezpośrednio, tylko wysyła intencje do systemów ECS.
- `MenuScene` odpowiada za wybór trybu gry, ustawienia i przejście do mapy.

## `Scene`
### Responsibility
Bazowa klasa dla wszystkich scen. Definiuje cykl życia, interfejs wejścia, aktualizacji i renderowania.

### Kluczowe metody
```cpp
class Scene {
public:
    virtual ~Scene() = default;
    virtual void OnEnter() = 0;
    virtual void OnExit() = 0;
    virtual void HandleInput() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void Render() = 0;
};
```

## `SceneManager`
### Responsibility
Przechowuje aktywną scenę, zmienia sceny i przekazuje do niej wywołania z głównej pętli gry.

### Kluczowe metody
```cpp
class SceneManager {
public:
    void SetScene(std::unique_ptr<Scene> nextScene);
    void HandleInput();
    void Update(float deltaTime);
    void Render();
    Scene* GetActiveScene();
};
```

### Przepływ
1. Główna pętla woła `SceneManager::HandleInput()`.
2. `SceneManager` deleguje do aktywnej sceny.
3. Scena wywołuje systemy ECS lub zmienia własny stan UI.
4. `SceneManager` może podmienić aktywną scenę po żądaniu sceny.

## `MenuScene`
### Responsibility
Ekran startowy. Obsługuje wybór opcji, wejście do mapy, wyjście z gry i proste ustawienia.

### Kluczowe metody
```cpp
class MenuScene : public Scene {
public:
    void OnEnter() override;
    void OnExit() override;
    void HandleInput() override;
    void Update(float deltaTime) override;
    void Render() override;
};
```

### Uwagi
- `MenuScene` może przechowywać lokalny stan UI.
- Po wyborze „Nowa gra” tworzy żądanie przejścia do `MapScene`.

## `MapScene`
### Responsibility
Główna scena rozgrywki. Wyświetla mapę kosmosu, zbiera input i przekazuje go do warstwy ECS.

### Kluczowe metody
```cpp
class MapScene : public Scene {
public:
    void OnEnter() override;
    void OnExit() override;
    void HandleInput() override;
    void Update(float deltaTime) override;
    void Render() override;
};
```

### Komunikacja z ECS
`MapScene` nie wykonuje bezpośrednio operacji typu „przesuń flotę” albo „zaatakuj planetę”. Zamiast tego:
```cpp
void MapScene::HandleInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        ecsController.QueueSelectEntity(GetMousePosition());
    }

    if (IsKeyPressed(KEY_SPACE)) {
        ecsController.QueueEndTurn();
    }
}
```

W `Update()` scena przekazuje zebrane komendy do systemów, a renderowanie czyta już zaktualizowany stan świata.

## Minimalny cykl życia
```cpp
int mainLoop(SceneManager& sceneManager) {
    while (!WindowShouldClose()) {
        sceneManager.HandleInput();
        sceneManager.Update(GetFrameTime());
        BeginDrawing();
        sceneManager.Render();
        EndDrawing();
    }
}
```
