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

---

## Contributions

| Member | Ownership | Scope |
| :--- | :--- | :--- |
| **Gilbert** | `map.c`, `engine.c` | Map parser and player movement |
| **Edrick** | `inventory.c` Inventory module | Pickup, print, and clear functions |
| **Justin** | `inventory.c` Item & potion actions | Picking up, selling, and using potions |
| **Sachio** | `combat.c` Combat & end state | Combat mechanics and game-over handling |
