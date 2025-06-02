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
        int player_count = get_number_of_players_in_team(gameboard, opponent_team);
        int bet = get_slate(get_player(gameboard, opponent_team, 0));

        for (int player_index = 1; player_index < player_count; player_index++) {
            // pari du joueur suivant est différent, pari aléatoire
            if (get_slate(get_player(gameboard, opponent_team, player_index)) != bet) return random_bet();
        }

        if (bet == 1) return -1; // toutes les joueuses parient "Victoire"
        return 1; // (bet1 == 0) toutes les joueuses parient "Défaite"
    }

    if (mode == 2) { // nombre de carte à jouer
        return aggressive_number_cards_to_play(joueuse);
    }

    if (mode == 3) { // carte à jouer
        return aggressive_card_to_play(joueuse);
    }

    return 0;
}