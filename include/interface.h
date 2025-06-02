#ifndef __INTERFACE_H
#define __INTERFACE_H

#include "board.h"
#include "player.h"
#include "card.h"

/**
 * \brief Display a board's info
 * \param gameboard the board containing the info to display
 */
void display_board(board gameboard);

/**
 * \brief Ask a player how much to gamble
 * \param joueuse the player to ask
 * \return The amount to gamble
 */
int ask_gamble(player joueuse);

/**
 * \brief Ask a player how many cards to play
 * \param joueuse the player to ask
 * \return The number of card to play
 */
int ask_number_of_played_cards(player joueuse);

/**
 * \brief Ask a player which card to play
 * \param joueuse the player to ask
 * \return The card to play
 */
card ask_card(player joueuse);

/**
 * \brief Display an endgame message and a board's info
 * \param gameboard the board containing the info to display
 */
void display_end_game(board gameboard);

/**
 * \brief Display a given message
 * \param str the message to display
 */
void display_message(char *str);

bet_color ask_bet_color(void);

#endif // __INTERFACE_H