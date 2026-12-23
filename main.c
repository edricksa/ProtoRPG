#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "memory_tracker.h"
#include "map.h"
#include "engine.h"
#include "combat.h"
#include "inventory.h"

#define MAX_LEVEL     10
#define MAP_PATH_MAX  256

int main(int argc, char *argv[])
{
    char **map_grid;
    char **next_grid;
    ItemNode *inventory_head;
    Player player;
    char map_path[MAP_PATH_MAX];
    char log_message[128];
    const char *direction_name;
    char command;
    int row_count, column_count;
    int next_row_count, next_column_count;
    int row_index, column_index;
    int player_x, player_y;
    int next_player_x, next_player_y;
    int inventory_count;
    int moves;
    int level_number, next_level_number;
    int level_change_pending, level_ready, player_found;
    int game_running, game_won, exit_code;
    int move_result;

    map_grid = NULL;
    next_grid = NULL;
    inventory_head = NULL;
    memset(&player, 0, sizeof(player));
    player.hp = 100;
    player.max_hp = 100;
    direction_name = "";
    row_count = 0;
    column_count = 0;
    next_row_count = 0;
    next_column_count = 0;
    player_x = 0;
    player_y = 0;
    next_player_x = 0;
    next_player_y = 0;
    inventory_count = 0;
    moves = 0;
    level_number = 0;
    next_level_number = 1;
    level_change_pending = 1;
    level_ready = 0;
    player_found = 0;
    game_running = 1;
    game_won = 0;
    exit_code = 0;
    move_result = MOVE_BLOCKED;
    log_message[0] = '\0';

    if (argc > 1) {
        if (strlen(argv[1]) >= MAP_PATH_MAX) {
            printf("Error: map path is too long.\n");
            return 1;
        }
        strcpy(map_path, argv[1]);
    } else {
        sprintf(map_path, "maps/level%d.map", next_level_number);
    }

    while (game_running) {
        if (level_change_pending) {
            level_change_pending = 0;
            level_ready = 0;
            player_found = 0;
            next_grid = NULL;

            if (map_load(map_path, &next_grid, &next_row_count, &next_column_count) == 0) {
                for (row_index = 0; row_index < next_row_count && !player_found; row_index++) {
                    for (column_index = 0; column_index < next_column_count; column_index++) {
                        if (next_grid[row_index][column_index] == 'P') {
                            next_player_x = column_index;
                            next_player_y = row_index;
                            next_grid[row_index][column_index] = '.';
                            player_found = 1;
                            break;
                        }
                    }
                }

                if (!player_found) {
                    printf("Error: map '%s' has no player start 'P'.\n", map_path);
                    map_free(next_grid, next_row_count);
                } else {
                    level_ready = 1;
                }
            }

            if (level_ready) {
                map_free(map_grid, row_count);
                map_grid = next_grid;
                row_count = next_row_count;
                column_count = next_column_count;
                player_x = next_player_x;
                player_y = next_player_y;
                level_number = next_level_number;
                sprintf(log_message, "You enter level %d.", level_number);
            } else if (map_grid == NULL) {
                exit_code = 1;
                game_running = 0;
            } else {
                strcpy(log_message, "Could not load the next level.");
            }

            if (!game_running) {
                break;
            }
        }

#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        printf("==================================================\n");
        printf(" TERMINAL DUNGEON - LEVEL %d (INVENTORY PART 2)\n", level_number);
        printf("==================================================\n");
        printf(" [STATS] HP: %d/%d | Gold: %d | Score: %d | Moves: %d\n",
               player.hp, player.max_hp, player.gold, player.score, moves);
        printf("--------------------------------------------------\n");
        printf(" [MAP]\n");
        for (row_index = 0; row_index < row_count; row_index++) {
            printf(" ");
            for (column_index = 0; column_index < column_count; column_index++) {
                if (column_index == player_x && row_index == player_y) {
                    putchar('P');
                } else {
                    putchar(map_grid[row_index][column_index]);
                }
            }
            putchar('\n');
        }
        printf("--------------------------------------------------\n");
        inventory_print(inventory_head, inventory_count);
        printf("--------------------------------------------------\n");
        printf(" [LOG] %s\n\n", log_message);
        printf(" Controls: [W] Up, [S] Down, [A] Left, [D] Right\n");
        printf(" Actions: [I] Use Potion, [X] Sell Item, [Q] Quit (Combat WIP)\n\n");
        printf(" Enter command: ");
        fflush(stdout);

        if (scanf(" %c", &command) != 1) {
            break;
        }
        command = (char)tolower((unsigned char)command);

        if (command == 'q') {
            game_running = 0;
        } else if (command == 'w' || command == 'a' || command == 's' || command == 'd') {
            if (command == 'w') {
                direction_name = "North";
            } else if (command == 's') {
                direction_name = "South";
            } else if (command == 'a') {
                direction_name = "West";
            } else {
                direction_name = "East";
            }

            move_result = engine_move(map_grid, row_count, column_count,
                                      &player_x, &player_y, command);

            if (move_result != MOVE_BLOCKED) {
                moves = moves + 1;
            }

            if (move_result == MOVE_BLOCKED) {
                strcpy(log_message, "Path blocked.");
            } else if (move_result == MOVE_ITEM) {
                inventory_pickup(&inventory_head, &inventory_count, map_grid,
                                 player_x, player_y, log_message);
            } else if (move_result == MOVE_STAIRS) {
                if (level_number >= MAX_LEVEL) {
                    game_won = 1;
                    game_running = 0;
                    strcpy(log_message, "You escaped the dungeon!");
                } else {
                    next_level_number = level_number + 1;
                    sprintf(map_path, "maps/level%d.map", next_level_number);
                    level_change_pending = 1;
                    strcpy(log_message, "You descend the stairs...");
                }
            } else if (move_result == MOVE_ENEMY) {
                strcpy(log_message, "Enemy spotted (combat not implemented yet).");
            } else {
                sprintf(log_message, "You moved %s.", direction_name);
            }
        } else if (command == 'i') {
            inventory_use(&inventory_head, &inventory_count, &player, log_message);
        } else if (command == 'x') {
            inventory_sell(&inventory_head, &inventory_count, &player, log_message);
        } else {
            strcpy(log_message, "Unknown command.");
        }
    }

    if (game_won) {
        printf("\n %s\n", log_message);
    }
    printf("\n Level reached: %d | Moves: %d | Gold: %d | Score: %d\n",
           level_number, moves, player.gold, player.score);

    inventory_clear(inventory_head);
    map_free(map_grid, row_count);
    print_memory_report();
    return exit_code;
}
