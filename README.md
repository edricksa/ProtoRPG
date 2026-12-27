# Terminal Dungeon

A modular C dungeon crawler organized by gameplay systems and memory tracking.

---

## Project Structure

```text
├── main.c            # Entry point, level loading, loop orchestration, cleanup & memory report
├── map.c             # Map file parsing and grid deallocation
├── engine.c          # Player movement and core game loop logic
├── inventory.c       # Inventory list operations (pickup, print, clear)
├── combat.c          # Combat loop, item pickup/selling, potion use & game-over flow
├── memory_tracker.c  # Allocation tracking and leak/usage reporting
└── maps/             # Dungeon layout files
```

## Build (Windows / GCC)

```powershell
gcc -Wall -Wextra -std=c17 main.c combat.c engine.c inventory.c map.c memory_tracker.c -o dungeon.exe
```

## Run

From the folder containing `dungeon.exe` and `maps/`:

```powershell
.\dungeon.exe
```

Or pass a specific map path:

```powershell
.\dungeon.exe maps/level1.map
```

## Distribution

For Windows downloads, package `dungeon.exe` together with the `maps/` folder in a `.zip` archive (or attach it to a GitHub Release) so relative map paths resolve properly.

---

## Contributions

| Member | Ownership | Scope |
| :--- | :--- | :--- |
| **Gilbert** | `map.c`, `engine.c` | Map parser and player movement |
| **Edrick** | `inventory.c` Inventory module | Pickup, print, and clear functions |
| **Justin** | `inventory.c` Item & potion actions | Picking up, selling, and using potions |
| **Sachio** | `combat.c` Combat & end state | Combat mechanics and game-over handling |
