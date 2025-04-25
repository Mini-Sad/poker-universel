#ifndef AGGRESSIVE_H
#define AGGRESSIVE_H

#include "../../include/player.h"
#include "../../include/board.h"

/**
 * @brief Returns the extreme index in the player's hand.
 * @param joueuse The player.
 * @param mode 0 to return the index of the maximum-value card, 1 for the minimum-value card.
 * @return The index of the extreme card.
 */
int get_extreme_index(player joueuse, int mode);

/**
 * @brief Determines the number of cards the player should play.
 * @param joueuse The player.
 * @return Returns 2 if the player's bet is 1 (Victoire), otherwise returns 1.
 */
int aggressive_number_cards_to_play(player joueuse);

/**
 * @brief Chooses which card index to play based on the player's bet.
 * @param joueuse The player.
 * @return The index of the card to play.
 */
int aggressive_card_to_play(player joueuse);

/**
 * @brief Main aggressive strategy function.
 * Modes:
 *   - 0: Bet decision (returns 1 for Victoire, -1 for Défaite)
 *   - 1: Number of cards to play (1 or 2)
 *   - 2: Card selection (returns the index of the card to play)
 * @attention Dependiing on the returned number of cards to play, it might require multiple call
 * to the function for the card selection
 * @param joueuse The player.
 * @param mode The decision mode.
 * @return The decision value, whose meaning depends on the mode.
 */
int aggressive(player joueuse, int mode);

#endif // AGGRESSIVE_H
