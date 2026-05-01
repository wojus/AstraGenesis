# Struktura projektu

## Cel
Docelowa struktura ma od razu oddzielać core, ECS, sceny, rendering i warstwę sterującą. Dzięki temu logika gry nie miesza się z Raylib ani z kodem scen.

## Proponowane drzewo
```text
docs/
  architektura/
    system_scen.md
    model_view_controller.md
    struktura_projektu.md

src/
  core/
    game.cpp
    game.h
    types.h
  ecs/
    registry.h
    entity.h
    command_queue.h
  components/
    position_component.h
    fleet_component.h
    planet_component.h
    selection_component.h
  systems/
    input_system.h
    movement_system.h
    battle_system.h
    ui_system.h
    render_system.h
  scenes/
    scene.h
    scene_manager.h
    menu_scene.h
    map_scene.h
  views/
    world_renderer.h
    camera2d_handler.h
    camera3d_handler.h
    ui_renderer.h
  controllers/
    ecs_controller.h
    menu_controller.h
    map_controller.h
```

## Odpowiedzialności katalogów
### `src/core`
Start gry, wspólne typy, konfiguracja i główny loop.

### `src/ecs`
Registry, encje, kolejka komend i podstawy integracji systemów.

### `src/components`
Czyste struktury danych bez zależności od Raylib.

### `src/systems`
Logika symulacji, wejścia, walki, UI i renderowania opartego o ECS.

### `src/scenes`
Nawigacja między ekranami i stan lokalny scen.

### `src/views`
Renderery i handlery kamer oparte o Raylib.

### `src/controllers`
Warstwa przekładania inputu i intencji scen na komendy ECS.

## Granice zależności
- `components`, `ecs` i większość `systems` powinny być możliwie niezależne od Raylib.
- `views` zależą od Raylib bezpośrednio.
- `scenes` i `controllers` mogą używać Raylib do zbierania inputu, ale nie powinny trzymać logiki świata.

## Zasady rozwoju
- Jedna scena = jeden główny kontekst UI lub tryb gry.
- Jeden system = jedna odpowiedzialność symulacyjna albo prezentacyjna.
- Dane gry trzymamy w komponentach, nie w scenach.
- `MapScene` komunikuje się ze światem wyłącznie przez kontroler i systemy.
