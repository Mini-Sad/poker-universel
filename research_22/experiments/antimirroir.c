#include "antimirroir.h"
#include "aggressive.h"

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
        return aggressive_number_cards_to_play(joueuse);
    }

    if (mode == 3) { // carte à jouer
        return aggressive_card_to_play(joueuse);
    }

    return 0;
}