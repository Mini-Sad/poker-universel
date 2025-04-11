#include "antimirroir.h"

#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"

#include <stdlib.h>

int random_bet() {
    if (rand()%2 == 0) return 1;
    return -1;
}

/**
 * Faites un premier pari aléatoire en début de tour. Si le premier pari de vos deux
 * adversaires est Victoire la première fois, pariez ensuite Défaite. Si vos deux
 * adversaires parient Défaite, votre second pari sera Victoire. Si, enfin, vos deux
 * adversaires parient différemment, pariez aléatoirement la deuxième fois. Jouez
 * ensuite comme l'algorithme agressif. 
 */

/**
 * modes : 
 *  - 0: 1er pari
 *  - 1: 2ème pari
 *  - 2: nombre de carte à jouer
 *  - 3: carte à jouer
 */
int antimirroir(board gameboard, int mode, player joueuse, int opponent_team) {
    if (mode == 0) { // 1er pari
        return random_bet();
    }

    if (mode == 1) { // 2ème pari
        // Récuperation des paris adversaires
        int bet1 = get_slate(get_player(gameboard, opponent_team, 0));
        int bet2 = get_slate(get_player(gameboard, opponent_team, 1));

        if (bet1 != bet2) return random_bet(); // les adversaires ont des paris différents
        if (bet1 == 1) return -1; // ils parient tous les deux "Victoire"
        return 1; // ils parient tous les deux "Défaite"
    }

    if (mode == 2) { // nombre de carte à jouer
        if (get_slate(joueuse) == 1) return 2;
        return 1;
    }

    if (mode == 3) { // carte à jouer
        int nb_cards = get_size_of_hand(joueuse);
        int out_index = -1;
        int value;

        if (get_slate(joueuse) == 1) { // à parier "Victoire"
            int max_value = -__INT32_MAX__;

            for (int card_index = 0; card_index < nb_cards; card_index++) {
                value = get_value(get_card_in_hand(joueuse, card_index));
                if (max_value < value) {
                    max_value = value;
                    out_index = card_index;
                }
            }

            return out_index;
        } else { // à parier "Défaite"
            int min_value = __INT32_MAX__;

            for (int card_index = 0; card_index < nb_cards; card_index++) {
                value = get_value(get_card_in_hand(joueuse, card_index));
                if (min_value > value) {
                    min_value = value;
                    out_index = card_index;
                }
            }

            return out_index;
        }
    }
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
 *  - 0: 1er pari
 *  - 1: 2ème pari
 *  - 2: nombre de carte à jouer
 *  - 3: carte à jouer
 */
int aggressive(player joueuse, int mode) {
    int nb_cards = get_size_of_hand(joueuse);
    int current_value = 0;
    
    int max_value = get_card_in_hand(joueuse, get_extreme_index(joueuse, 0));
    int min_value = get_card_in_hand(joueuse, get_extreme_index(joueuse, 1));

    // A - 1 >= 5 - B  <=>  A + B >= 6
    if (min_value + max_value < 6) return -1;
    else return 1;
}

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

int aggressive_card();