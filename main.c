#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "memory_tracker.h"
#include "map.h"

#define MAX_LEVEL     10
#define MAP_PATH_MAX  256

int main(int argc, char *argv[])
{
    char **map_grid;
    char **next_grid;
    char map_path[MAP_PATH_MAX];
    char log_message[128];
    char command;
    int row_count, column_count;
    int next_row_count, next_column_count;
    int row_index, column_index;
    int player_x, player_y;
    int next_player_x, next_player_y;
    int level_number, next_level_number;
    int level_change_pending, level_ready, player_found;
    int game_running, exit_code;

    map_grid = NULL;
    next_grid = NULL;
    row_count = 0;
    column_count = 0;
    next_row_count = 0;
    next_column_count = 0;
    player_x = 0;
    player_y = 0;
    next_player_x = 0;
    next_player_y = 0;
    level_number = 0;
    next_level_number = 1;
    level_change_pending = 1;
    level_ready = 0;
    player_found = 0;
    game_running = 1;
    exit_code = 0;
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
                sprintf(log_message, "Loaded level %d.", level_number);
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
        printf(" TERMINAL DUNGEON - LEVEL %d (MAP ONLY)\n", level_number);
        printf("==================================================\n");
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
        printf(" [LOG] %s\n", log_message);
        printf(" [Q] Quit\n");
        printf(" Enter command: ");
        fflush(stdout);

        if (scanf(" %c", &command) != 1) {
            break;
        }
        command = (char)tolower((unsigned char)command);

        if (command == 'q') {
            game_running = 0;
        } else {
            strcpy(log_message, "Only map loading is implemented.");
        }
    }

    map_free(map_grid, row_count);
    print_memory_report();
    return exit_code;
}
