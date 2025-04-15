#include "aggressive.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include <limits.h>
#include <stdlib.h>

/**
 * @brief Scans through the player's hand and returns the index of the extreme card.
 * @param joueuse The player.
 * @param mode 0 to select the maximum-value card, 1 to select the minimum-value card.
 * @return The index of the extreme card.
 */
int aggressive_get_extreme_index(player joueuse, int mode) {
    int nb_cards = get_size_of_hand(joueuse);
    int min_value = INT_MAX;
    int max_value = INT_MIN;
    int index = -1;
    
    for (int i = 0; i < nb_cards; i++) {
        int val = get_value(get_card_in_hand(joueuse, i));
        if (mode == 0) { // Maximum value
            if (val > max_value) {
                max_value = val;
                index = i;
            }
        } else if (mode == 1) { // Minimum value
            if (val < min_value) {
                min_value = val;
                index = i;
            }
        }
    }
    return index;
}

/**
 * @brief Determines the number of cards to play.
 * If the player's bet (slate) is 1 (Victoire), the strategy plays 2 cards;
 * otherwise, if -1 (Défaite), it plays 1 card.
 * @param joueuse The player.
 * @return The number of cards to play.
 */
int aggressive_number_cards_to_play(player joueuse) {
    if (get_slate(joueuse) == 1)
        return 2;
    return 1;
}

/**
 * @brief Selects a card index to play based on the player's bet.
 * For a bet of 1, chooses the maximum-value card; for -1, the minimum-value card.
 * @param joueuse The player.
 * @return The index of the card to play.
 */
int aggressive_card_to_play(player joueuse) {
    int index;
    if (get_slate(joueuse) == 1) {
        index = aggressive_get_extreme_index(joueuse, 0);
    } else {
        index = aggressive_get_extreme_index(joueuse, 1);
    }
    return index;
}

/**
 * @brief Main aggressive strategy function.
 * Modes:
 *   - 0: Bet decision. It evaluates the extreme cards in hand:
 *          If (min_value + max_value) < 6, returns -1 (Défaite), otherwise returns 1 (Victoire).
 *   - 1: Returns the number of cards to play (1 or 2).
 *   - 2: Returns the card index to play based on the aggressive strategy.
 * @param joueuse The player.
 * @param mode The decision mode (0, 1, or 2).
 * @return The decision value, whose meaning depends on the mode.
 */
int aggressive(player joueuse, int mode) {
    if (mode == 0) {
        int max_index = aggressive_get_extreme_index(joueuse, 0);
        int min_index = aggressive_get_extreme_index(joueuse, 1);
        int max_val = get_value(get_card_in_hand(joueuse, max_index));
        int min_val = get_value(get_card_in_hand(joueuse, min_index));
        // Rule: if (min + max) < 6, bet Défaite (-1); otherwise, bet Victoire (1)
        if (min_val + max_val < 6) return -1;
        return 1;
    }
    else if (mode == 1) {
        return aggressive_number_cards_to_play(joueuse);
    }
    else if (mode == 2) {
        return aggressive_card_to_play(joueuse);
    }
    return 0;
}
