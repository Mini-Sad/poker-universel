#ifndef __CARD_H
#define __CARD_H

/**
 * \typedef card
 * Abstract type representing a card. A card stores an id and a value.
 */
typedef struct card* card;

typedef enum{
    RED,
    BLACK,
}color;

/**
 * \brief Allocate memory for a new card
 * \return The allocated card
 */
card create_card(void);

/**
 * \brief Free the memory allocated by a card
 * \param gamecard the card to free
 */
void free_card(card gamecard);

/**
 * \brief Get a card's id
 * \param gamecard the card to get the id
 * \return The id of the card
 */
int get_card_id(card gamecard);

/**
 * \brief Get a card from an id
 * \param id the id of the card
 * \return The card with the given id
 */
card get_card_by_id(int id);

/**
 * \brief Get a card's value
 * \param gamecard the card to check
 * \return The value of the card
 */
int get_value(card gamecard);

/**
 * \brief Replace a card's value
 * \param gamecard the card to set the value of
 * \param value the value to set
 */
void set_value(card gamecard, int value);

color get_card_color(card gamecard);

void set_card_color(card gamecard,color couleur);

#endif // __CARD_H