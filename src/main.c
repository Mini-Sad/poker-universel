#include "../include/interface.h"
#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include <stdlib.h>
#include <time.h>

#define NB_TEAM 2
#define NB_PLAYER_IN_TEAM 2
#define NB_CARD 20
#define NB_ROUND 3


int main() {
	srand(time(NULL)); // Initialisation de la graine pour le mélange

	// Déclaration des variables

	board gameboard = create_board();
	card *deck = malloc(NB_CARD * sizeof(card));
	player *players = malloc(NB_TEAM * NB_PLAYER_IN_TEAM * sizeof(player));
	int *points = malloc((NB_TEAM+1) * sizeof(int)); // points stores the maximum points at index NB_TEAM

	card current_card; // to handle a card
	player current_player; // to handle a player
	int bet, nb_cards, best_team, score;


	// Initialisation des équipes

	for (int i = 0; i < NB_TEAM; i++) {
		add_team(gameboard);
	}
	display_message("Teams created");

	for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
		players[player_index] = create_player();
		add_player_to_team(gameboard, player_index%2, players[player_index]); // les joueuses avec i pair sont ensemble
	}
	display_message("Players added");

	// Initialisation des cartes

	for (int card_index = 0; card_index < NB_CARD; card_index++) {
		deck[card_index] = create_card();
		set_value(deck[card_index], (card_index%5)+1); // la valeur (card_index%5)+1 boucle de 1 à 5, 4 fois
	}
	display_message("Cards created");

	// Génération d'un mélange avec l'algorithme de Fisher-Yates
	for (int card_index = NB_CARD-1; card_index > 0; card_index--) {
		int swap_index = rand()%card_index;
		current_card = deck[card_index];
		deck[card_index] = deck[swap_index];
		deck[swap_index] = current_card;
	}

	// Distribution des cartes
	for (int card_index = 0; card_index < NB_CARD; card_index++) {
		current_player = get_player(gameboard, card_index%2, (card_index/2)%2); // comptage binaire jusqu'à 4 pour distribuer les cartes
		add_card_to_hand(current_player, deck[card_index]);
	}
	display_message("Cards distiributed");
	free(deck);


	// Boucle de jeu

	for (int round = 0; round < NB_ROUND; round++) {

		// Initialisation des points des équipes

		for (int team_index = 0; team_index < NB_TEAM; team_index++) {
			points[team_index] = 0;
		}
		points[NB_TEAM] = -1;

		// Premier pari des player

		display_message("Paris: Victoire:>0, Défaite:<0");
		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			bet = ask_gamble(current_player);
			
			while (bet == 0) {
				display_message("Invalid bet! You can only bet >0 for \"Victoire\" or <0 for \" Défaite\"!");
				bet = ask_gamble(current_player);
			}

			set_slate(current_player, bet);
			bet_color couleur= ask_bet_color();
			set_bet_color(current_player, couleur);
		}

		// Affichage des paris

		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			bet = get_slate(current_player);

			if (bet > 0) {
				display_message("Joueuse a parié \"Défaite\".");
			} else { /* bet < 0 */
				display_message("Joueuse a parié \"Victoire\".");
			}
		}


		// Deuxième pari des player

		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			bet = ask_gamble(current_player);
			
			while (bet == 0) {
				display_message("Invalid bet! You can only bet >0 for \"Victoire\" or <0 for \" Défaite\"!");
				bet = ask_gamble(current_player);
			}

			set_slate(current_player, bet);
			bet_color couleur = ask_bet_color();
			set_bet_color(current_player, couleur);
		}

		// Placement des cartes

		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			nb_cards = ask_number_of_played_cards(current_player);

			while (nb_cards != 1 && nb_cards != 2) {
				display_message("Invalid amount! You can only play 1 or 2 cards!");
				nb_cards = ask_number_of_played_cards(current_player);
			}

			for (int card_index = 0; card_index < nb_cards; card_index++) {
				current_card = ask_card(current_player);
				remove_card_from_hand(current_player, current_card);
				play_card(current_player, current_card);
			}
		}

		// Compte des points des cartes jouées et comparaison

		for (int team_index = 0; team_index < NB_TEAM; team_index++) {
			int score=0;
			player p=get_player(gameboard, team_index, 0);
			bet_color couleur = get_bet_color(p);
			for (int player_index = 0; player_index < NB_PLAYER_IN_TEAM; player_index++) {
				current_player = get_player(gameboard, team_index, player_index);
				nb_cards = get_number_of_played_cards(current_player);

				for (int card_index = 0; card_index < nb_cards; card_index++) {
					current_card = get_played_card(current_player, 0); // index are reajusted when a card is removed
					color col = get_card_color(current_card);
                    if (couleur == BET_MULTICOLOR ||(couleur == BET_RED && col == RED) ||(couleur == BET_BLACK && col == BLACK)) {
                points[team_index] += get_value(current_card);
            }
					remove_played_card(current_player, current_card);
					add_out_of_game_card(gameboard, current_card);
				}
			}

			if (points[NB_TEAM] == points[team_index]) { // tie
				best_team = -1;
			}
			else if (points[NB_TEAM] < points[team_index]) {
				best_team = team_index;
				points[NB_TEAM] = points[team_index];
			}
		}

		// Scores des équipes

		if (best_team != -1) { // no points given in case of a tie
			for (int player_index = 0; player_index < (NB_TEAM*NB_PLAYER_IN_TEAM); player_index++) {
				current_player = get_player(gameboard, player_index%2, (player_index/2)%2); // comptage binaire jusqu'à 4 pour itérer sur les player
				bet = get_slate(current_player);

				if (bet == -1) { // Défaite
					for (int team_index = 0; team_index < NB_TEAM; team_index++) {
						if (team_index != best_team) {
							score = get_score_of_team(gameboard, team_index) + 1;
							set_score_of_team(gameboard, team_index, score);
						}
					}
				}
				else { // Victoire
					score = get_score_of_team(gameboard, best_team) + 1;
					set_score_of_team(gameboard, best_team, score);
				}
			}
		}
	}
	
	display_end_game(gameboard);

	// Libération de la mémoire

	for (int card_index = 0; card_index < NB_CARD; card_index++) {
		current_card = get_card_by_id(card_index);
		free_card(current_card);
	}

	for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
		current_player = get_player_by_id(player_index);
		free_player(current_player);
	}

	free_board(gameboard);

	return 0;
}

