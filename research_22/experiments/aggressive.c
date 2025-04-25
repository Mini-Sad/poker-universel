#include "aggressive.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include <stdlib.h>


/**
 * modes :
 *  - 0: max
 *  - 1: min
 */
int get_extreme_index(player joueuse, int mode) {
    int nb_cards = get_size_of_hand(joueuse);
    int min_value = __INT32_MAX__;
    int max_value = -__INT32_MAX__;
    int out_index = -1;
    int value;

    for (int card_index = 0; card_index < nb_cards; card_index++) {
        value = get_value(get_card_in_hand(joueuse, card_index));

        if (mode == 0 && max_value < value) {
            max_value = value;
            out_index = card_index;
        }

        if (mode == 1 && min_value > value) {
            min_value = value;
            out_index = card_index;
        }
    }

    return out_index;
}

int aggressive_number_cards_to_play(player joueuse) {
    if (get_slate(joueuse) == 1) return 2;
    return 1;
}

int aggressive_card_to_play(player joueuse) {
    int out_index = -1;

    if (get_slate(joueuse) == 1) { // à parier "Victoire"
        out_index = get_extreme_index(joueuse, 0); // récupère l'index max
    } else { // à parier "Défaite"
        out_index = get_extreme_index(joueuse, 1); // récupère l'index min
    }

    return out_index;
}

/**
 * La joueuse regarde sa plus grande carte et sa plus petite carte. Soit A le numéro
 * de la plus petite carte et B le numéro de la plus grande carte. Elle parie Victoire
 * si A - 1 ≥ 5 - B et Défaite sinon. Son pari ne change pas pendant le tour. Elle
 * envoie ensuite ses deux plus grandes cartes dans le premier cas, ou sa carte s'il
 * ne lui en reste q'une. Dans le second cas, elle envoie sa plus petite carte.
 */

 /**
 * modes : 
 *  - 0: paris
 *  - 1: nombre de carte à jouer
 *  - 2: carte à jouer
 */
int aggressive(player joueuse, int mode) {
    if (mode == 0) {
        int max_value = get_value(get_card_in_hand(joueuse, get_extreme_index(joueuse, 0)));
        int min_value = get_value(get_card_in_hand(joueuse, get_extreme_index(joueuse, 1)));

        // A - 1 >= 5 - B  <=>  A + B >= 6
        if (min_value + max_value < 6) return -1;
        return 1;
    }

    if (mode == 1) {
        return aggressive_number_cards_to_play(joueuse);
    }

    if (mode == 2) {
        return aggressive_card_to_play(joueuse);
    }

    return 0;
}
