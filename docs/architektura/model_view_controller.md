# ECS jako model architektury gry

## Cel
W tej grze logika świata jest opisana przez ECS. Encje identyfikują obiekty, komponenty trzymają dane, a systemy wykonują aktualizację, renderowanie i obsługę wejścia.

## Dlaczego ECS
- Dobrze skaluje się dla dużej liczby flot, planet i obiektów kosmicznych.
- Oddziela dane od logiki.
- Ułatwia testowanie systemów bez Raylib.
- Pozwala rozdzielić render, input i symulację.

## Model
### Responsibility
Model to dane gry przechowywane w ECS: encje i komponenty opisujące galaktykę, planety, floty, ruch, właściciela i stan ekonomiczny.

### Przykładowe komponenty
```cpp
struct PositionComponent { Vector2 position; };
struct VelocityComponent { Vector2 velocity; };
struct FleetComponent { int ownerId; int ships; };
struct PlanetComponent { int ownerId; int population; int production; };
struct SelectionComponent { bool selected; };
```

### Przykładowe encje
```cpp
Entity planet = registry.CreateEntity();
registry.AddComponent<PlanetComponent>(planet, { .ownerId = 0, .population = 120, .production = 8 });
registry.AddComponent<PositionComponent>(planet, { .position = { 500.0f, 240.0f } });
```

## View
### Responsibility
View renderuje stan ECS przy pomocy Raylib. Nie oblicza logiki symulacji, tylko czyta komponenty i zamienia je na obraz.

### Kluczowe elementy
```cpp
class Camera2DHandler {
public:
    void Update(float deltaTime);
    Camera2D GetCamera() const;
};

class Camera3DHandler {
public:
    void Update(float deltaTime);
    Camera3D GetCamera() const;
};

class WorldRenderer {
public:
    void RenderGalaxy(const Registry& registry);
    void RenderSelection(const Registry& registry);
};
```

### Zasada
Renderowanie korzysta z danych po aktualizacji systemów. Nie powinno mutować stanu gry.

## Controller / Systemy sterujące
### Responsibility
Warstwa sterująca przetwarza input, zamienia go na komendy i uruchamia systemy ECS. W praktyce to połączenie kontrolera sceny, logiki oraz systemów symulacji.

### Kluczowe systemy
```cpp
class InputSystem {
public:
    void ProcessInput(const InputState& input, Registry& registry);
};

class SelectionSystem {
public:
    void UpdateSelection(Registry& registry, const Vector2& mouseWorldPos);
};

class MovementSystem {
public:
    void UpdateMovement(Registry& registry, float deltaTime);
};

class BattleSystem {
public:
    void ResolveCombat(Registry& registry);
};

class UiSystem {
public:
    void UpdateUi(Registry& registry);
};
```

## Komunikacja MapScene z ECS
`MapScene` nie wywołuje bezpośrednio operacji na encjach. Zamiast tego przekazuje intencje do kontrolera/systemów.

```cpp
void MapScene::HandleInput() {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        controller.EnqueueCommand(SelectAtMouseCommand{});
    }

    if (IsKeyPressed(KEY_M)) {
        controller.EnqueueCommand(MoveSelectedFleetCommand{ GetMousePosition() });
    }
}

void MapScene::Update(float deltaTime) {
    controller.Update(deltaTime);
}
```

### Przepływ danych
1. `MapScene` zbiera input z Raylib.
2. `MapScene` przekazuje komendy do kontrolera.
3. Kontroler uruchamia systemy ECS.
4. Systemy aktualizują registry.
5. View renderuje nowy stan registry.

## Wariant implementacyjny ECS
### EnTT
Rekomendowany wariant dla szybszej implementacji. Daje gotowy registry, komponenty i wygodne iterowanie po encjach.

### Minimalny własny ECS
Alternatywa dla pełnej kontroli nad kodem. Potrzebuje własnego registry, magazynów komponentów i prostego mechanizmu systemów.

## Minimalny szkielet pętli
```cpp
void GameFrame(MapScene& scene, Registry& registry) {
    scene.HandleInput();
    scene.Update(GetFrameTime());
    movementSystem.UpdateMovement(registry, GetFrameTime());
    battleSystem.ResolveCombat(registry);
    worldRenderer.RenderGalaxy(registry);
}
```
