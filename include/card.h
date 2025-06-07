#ifndef __CARD_H
#define __CARD_H

/**
 * \typedef card
 * Abstract type representing a card. A card stores an id and a value.
 */
typedef struct card* card;

typedef enum{
    RED,
    BLACK
}color;

/**
 * E.4 Cards can be of two types: normal or special. 
 */
typedef enum {
    CARD_NORMAL,
    CARD_SPECIAL
} card_type;


/**
 * E.4 Special cards are identified by an ID.
 */
typedef enum {
    NONE = 0,
    THUY_VO,
    DAVID_ROUSSEL,
    ABASS_SAGNA,
    RENAUD_RIOBOO,
    KEVIN_GOILARD,
    LAURENCE_BOURARD,
    ANNE_LAURE_LIGOZAT,
    VINCENT_FAGNON,
    VALENTIN_HONORE,
    FETIA_BANNOUR,
    CHRISTOPHE_MOUILLERON,
    DJIBRIL_DEMBELE,
    LUCIENNE_PACAVE,
    LAWANDA_GAYDU,
    MATHILDE_MOUGEOT,
    DIMITRI_WATEL,
    CYRIL_BENEZET,
    MARIE_SZAFRANSKI,
    NUM_SPECIAL_CARDS
} special_effect;

/**
 * E.4
 * \brief Create a new card
 * \param id The ID of the special card, or NONE for a normal card
 * \return The created card
 */
card create_special_card(special_effect id);

/**
 * E.4
 * \brief Check if a card is special
 * \param c The card to check
 * \return 1 if the card is special, 0 otherwise
 */
int is_special(card c); 

/**
 * E.4
 * \brief Get the special effect of a card
 * \param c The card to check
 * \return The special effect of the card, or NONE if it is not special
 */
special_effect get_special_effect(card c); 

/**
 * E.4
 * \brief Get the name of a special card
 * \param c The card to check
 * \return The name of the special card, or NULL if it is not special
 */
const char* get_special_name(card c);  

/**
 * E.4
 * \brief Get the description of a special card
 * \param c The card to check
 * \return The description of the special card, or NULL if it is not special
 */
const char* get_special_description(card c); 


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

void set_card_color(card gamecard,color col);

#endif // __CARD_H