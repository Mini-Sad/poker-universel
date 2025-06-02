#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

/**
 * @brief Abstract type representing a player.
 */
typedef struct player* player;

typedef enum {
    BET_RED,
    BET_BLACK,
    BET_MULTICOLOR} 
    bet_color;

/**
 * @brief Creates a new player.
 * @return A new player instance.
 */
player create_player(void);

/**
 * @brief Frees the memory allocated for a player.
 * @param joueuse The player to be freed.
 */
void free_player(player joueuse);

/**
 * @brief To get the unique identifier of a player.
 * @param joueuse The player whose ID is to be returned.
 * @return The player's unique ID.
 */
int get_player_id(player joueuse);

/**
 * @brief To get a player by their unique ID.
 * @param id The ID of the player.
 * @return The player associated with the given ID.
 */
player get_player_by_id(int id);

/**
 * @brief Adds a card to the player's hand.
 * @param joueuse The player.
 * @param carte The card to be added to joueuse's hand.
 */
void add_card_to_hand(player joueuse, card carte);

/**
 * @brief Gets the number of cards in a player's hand.
 * @param joueuse The player.
 * @return The number of cards in hand.
 */
int get_size_of_hand(player joueuse);

/**
 * @brief To get a card from the player's hand by index.
 * @param joueuse The player.
 * @param card_index The index of the card in hand.
 * @return The requested card.
 */
card get_card_in_hand(player joueuse, int card_index);

/**
 * @brief Plays a card from the player's hand (add to played cards)
 * @param joueuse The player.
 * @param carte The card to be played.
 */
void play_card(player joueuse, card carte);

/**
 * @brief Removes a specific card from the player's hand.
 * @param joueuse The player.
 * @param carte The card to be removed.
 */
void remove_card_from_hand(player joueuse, card carte);

/**
 * @brief Gets the number of cards a player has played.
 * @param joueuse The player.
 * @return The number of played cards.
 */
int get_number_of_played_cards(player joueuse);

/**
 * @brief To get a played card by index.
 * @param joueuse The player.
 * @param card_index The index of the played card.
 * @return The requested played card.
 */
card get_played_card(player joueuse, int card_index);

/**
 * @brief Removes a specific card from the played cards.
 * @param joueuse The player.
 * @param carte The card to be removed.
 */
void remove_played_card(player joueuse, card carte);

/**
 * @brief To get the value of the player's slate.
 * @param joueuse The player.
 * @return The (bet)value of the slate.
 */
int get_slate(player joueuse);

/**
 * @brief Sets the value of the player's slate.
 * @param joueuse The player.
 * @param n The new (bet)value for the slate.
 */
void set_slate(player joueuse, int n);

/**
 * @brief Get the amounts of tokens a player has
 * @param joueuse the player
 * @return The amount of tokens
 */
int get_tokens(player);

/**
 * @brief Set the amount of tokens a player has
 * @param joueuse the player
 * @param jetons the amount of tokens to set
 */
void set_tokens(player, int);

void set_bet_color(player joueuse,bet_color color);

bet_color get_bet_color(player joueuse);

#endif // PLAYER_H
