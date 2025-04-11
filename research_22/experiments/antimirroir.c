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
int antimirroir(board gameboard, int opponent_index, int first_turn) {
    int* first_bets = calloc(opponent_index, sizeof(int));

    if (first_turn == 1) return random_bet();

    // Récuperation des paris
    first_bets[0] = get_slate(get_player(gameboard, opponent_index, 0));
    first_bets[1] = get_slate(get_player(gameboard, opponent_index, 1));

    if (first_bets[0] != first_bets[1]) return random_bet();
    if (first_bets[0] == 1) return -1;
    return 1;
}

/**
 * La joueuse regarde sa plus grande carte et sa plus petite carte. Soit A le numéro
 * de la plus petite carte et B le numéro de la plus grande carte. Elle parie Victoire
 * si A - 1 ≥ 5 - B et Défaite sinon. Son pari ne change pas pendant le tour. Elle
 * envoie ensuite ses deux plus grandes cartes dans le premier cas, ou sa carte s'il
 * ne lui en reste q'une. Dans le second cas, elle envoie sa plus petite carte.
 */
int aggressive(player joueuse) {
    int min_value = __INT32_MAX__, max_value = -min_value;
    int nb_cards = get_size_of_hand(joueuse);
    int current_value = 0;

    for (int card_index = 0; card_index < nb_cards; card_index++) {
        current_value = get_value(get_card_in_hand(joueuse, card_index));

        if (min_value > current_value) min_value = current_value;
        if (max_value < current_value) max_value = current_value;
    }

    // A - 1 >= 5 - B  <=>  A + B >= 6
    if (min_value + max_value < 6) return -1;
    else return 1;
}