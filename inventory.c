
#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "combat.h"
#include "inventory.h"

/* Set the information of an item based on its map symbol. */
static void set_item_data(ItemNode *item, char symbol)
{
    item->symbol = symbol;
    item->next = NULL;

    if (symbol == 'm') {
        strcpy(item->name, "Minor Potion");
        item->heal_amount = 10;
        item->sell_value = 0;
    } else if (symbol == 'M') {
        strcpy(item->name, "Health Potion");
        item->heal_amount = 20;
        item->sell_value = 0;
    } else if (symbol == 'G') {
        strcpy(item->name, "Greater Potion");
        item->heal_amount = 40;
        item->sell_value = 0;
    } else if (symbol == 'S') {
        strcpy(item->name, "Iron Sword");
        item->heal_amount = 0;
        item->sell_value = 30;
    } else if (symbol == 'R') {
        strcpy(item->name, "Map Scroll");
        item->heal_amount = 0;
        item->sell_value = 20;
    } else if (symbol == 'T') {
        strcpy(item->name, "Gold Idol");
        item->heal_amount = 0;
        item->sell_value = 50;
    } else {
        strcpy(item->name, "Unknown Item");
        item->heal_amount = 0;
        item->sell_value = 5;
    }
}

/* Append a new node to the end of the inventory list. */
static void append_item(ItemNode **head, ItemNode *new_node)
{
    ItemNode *tail;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    tail = *head;

    while (tail->next != NULL) {
        tail = tail->next;
    }

    tail->next = new_node;
}

int inventory_pickup(ItemNode **head, int *item_count, char **map_grid,
                     int player_x, int player_y, char *message)
{
    ItemNode *new_node;
    ItemNode *old_head;
    char picked_symbol;
    int squeezed;

    squeezed = 0;
    picked_symbol = map_grid[player_y][player_x];

    /* Allocate memory before modifying the map or inventory. */
    new_node = (ItemNode *)MALLOC(sizeof(ItemNode));

    if (new_node == NULL) {
        sprintf(message, "Out of memory: could not pick up the item.");
        return PICKUP_FAILED;
    }

    /* Initialize the new inventory node. */
    set_item_data(new_node, picked_symbol);

    /* Handle a full inventory using Map-Squeezing. */
    if (*item_count >= INVENTORY_CAPACITY) {
        old_head = *head;

        map_grid[player_y][player_x] = old_head->symbol;
        *head = old_head->next;

        sprintf(message, "Inventory full! Dropped %s, picked up %s.",
                old_head->name, new_node->name);

        FREE(old_head);
        *item_count = *item_count - 1;
        squeezed = 1;
    } else {
        map_grid[player_y][player_x] = '.';

        sprintf(message, "Picked up %s.", new_node->name);
    }

    /* Add the new item to the end of the list. */
    append_item(head, new_node);

    *item_count = *item_count + 1;

    if (squeezed) {
        return PICKUP_SQUEEZED;
    }

    return PICKUP_OK;
}

int inventory_use(ItemNode **head, int *item_count,
                  Player *player, char *message)
{
    ItemNode *current;
    ItemNode *previous;

    previous = NULL;
    current = *head;

    /* Find the first item that can heal the player. */
    while (current != NULL && current->heal_amount <= 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        strcpy(message, "You have no usable items.");
        return 0;
    }

    /* Remove the selected item from the linked list. */
    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    /* Apply the healing effect before freeing the node. */
    combat_use_potion(player, current->heal_amount, message);

    FREE(current);
    *item_count = *item_count - 1;

    return 1;
}

int inventory_sell(ItemNode **head, int *item_count,
                   Player *player, char *message)
{
    ItemNode *current;
    ItemNode *previous;
    int gold_earned;

    previous = NULL;
    current = *head;

    /* Find the first item that cannot heal the player. */
    while (current != NULL && current->heal_amount > 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        strcpy(message, "You have nothing useless to sell.");
        return 0;
    }

    /* Remove the selected item from the linked list. */
    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    /* Update player statistics before freeing the node. */
    gold_earned = current->sell_value;

    player->gold = player->gold + gold_earned;
    player->score = player->score + gold_earned;

    sprintf(message, "Sold %s for %d gold.",
            current->name, gold_earned);

    FREE(current);
    *item_count = *item_count - 1;

    return 1;
}

void inventory_print(ItemNode *head, int item_count)
{
    ItemNode *current;
    int slot_number;

    printf(" [INVENTORY] (Capacity: %d/%d)\n",
           item_count, INVENTORY_CAPACITY);

    current = head;
    slot_number = 1;

    /* Display every item in the linked list. */
    while (current != NULL) {
        printf(" %d. %s\n", slot_number, current->name);

        current = current->next;
        slot_number++;
    }
}

void inventory_clear(ItemNode *head)
{
    ItemNode *current;
    ItemNode *next_node;

    current = head;

    /* Free every node in the linked list. */
    while (current != NULL) {
        next_node = current->next;

        FREE(current);

        current = next_node;
    }
}
