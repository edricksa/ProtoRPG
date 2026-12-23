#include <stdio.h>
#include "combat.h"

int combat_use_potion(Player *player, int heal_amount, char *message)
{
    int old_hp, total_after_heal;

    old_hp = player->hp;

    if (heal_amount <= 0) {
        sprintf(message, "The potion has no effect.");
        return 0;
    }

    total_after_heal = player->hp + heal_amount;

    if (total_after_heal > player->max_hp) {
        /* Overheal Toxicity: the magic backfires, integer division */
        player->hp = total_after_heal / 2;
        sprintf(message, "TOXICITY! The potion backfires. HP %d -> %d.",
                old_hp, player->hp);
        return 1;
    }

    player->hp = total_after_heal;
    sprintf(message, "You healed %d HP. HP %d -> %d.",
            heal_amount, old_hp, player->hp);
    return 0;
}
