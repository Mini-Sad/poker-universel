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


void mix_cards(card *deck);

void swap(card *a, card *b);


int main() {
	// Initialisation de la grain pour le mélange

	srand(time(NULL));

	// Déclaration des variables et initialisation des variables

	board gameboard = create_board();
	card played_card, *deck = malloc(20 * sizeof(card));
	player joueuse;
	int bet, nb_card, best_team, score;
	int *points = calloc(NB_TEAM+1, sizeof(int)); // points garde le meilleur score en indice NB_TEAM


	// Initialisation des équipes

	for (int i = 0; i < NB_TEAM; i++) add_team(gameboard);
	display_message("Teams created");

	for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
		joueuse = create_player();
		add_player_to_team(gameboard, i%2, joueuse); // les joueuses avec i pair sont ensemble
	}
	display_message("Players added");

	// Initialisation des cartes

	for (int i = 0; i < NB_CARD; i++) {
		deck[i] = create_card();
		set_value(deck[i],(i%5)+1); // la valeur (i%5)+1 boucle de 1 à 5, 4 fois
	}
	display_message("Cards created");

	// Distribution des cartes

	for (int i = 0; i < 3; i++) mix_cards(deck); // nombre de mélange modifiable, ici 3
	for (int i = 0; i < NB_CARD; i++) {
		joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour distribuer les cartes
		add_card_to_hand(joueuse, deck[i]);
	}
	display_message("Cards distiributed");


	// Boucle de jeu
	
	for (int round = 0; round < NB_ROUND; round++) {
		
		// Premier pari des player

		display_message("Paris: Victoire:1, Défaite:-1");
		for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
			joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
			bet = ask_gamble(joueuse);
			set_slate(joueuse, bet);
		}

		// Affichage des paris

		for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
			joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
			bet = get_slate(joueuse);

			switch (bet) {
			case -1:
				display_message("Joueuse a parié \"Défaite\".");
				break;
			case 1:
				display_message("Joueuse a parié \"Victoire\".");
				break;
			default:
				/* This case should never be reached */
				break;
			}
		}

		// Deuxième pari des player

		for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
			joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
			bet = ask_gamble(joueuse);
			set_slate(joueuse, bet);
		}

		// Placement des cartes

		for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
			joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
			nb_card = ask_number_of_played_cards(joueuse);
			for (int j = 0; j < nb_card; j++) {
				played_card = ask_card(joueuse);
				play_card(joueuse, played_card);
			}
		}
		
		// Points des cartes et comparaison

		for (int team_index = 0; team_index < NB_TEAM; team_index++) {
			for (int player_index = 0; player_index < NB_PLAYER_IN_TEAM; player_index++) {
				joueuse = get_player(gameboard, team_index, player_index);
				nb_card = get_number_of_played_cards(joueuse);
				for (int card_index = 0; card_index < nb_card; card_index++) {
					played_card = get_played_card(joueuse, card_index);
					points[team_index] += get_value(played_card);
				}
			}

			if (points[NB_TEAM] == points[team_index]) best_team = -1;
			else if (points[NB_TEAM] < points[team_index]) {
				best_team = team_index;
				points[NB_TEAM] = points[team_index];
			}
		}

		// Points des équipes

		if (best_team != -1) {
			for (int i = 0; i < (NB_TEAM*NB_PLAYER_IN_TEAM); i++) {
				joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
				bet = get_slate(joueuse);
			
				if (bet == 0) { // Défaite
					for (int team_index = 0; team_index < NB_TEAM; team_index++) {
						if (team_index != best_team) {
							score = get_score_of_team(gameboard, team_index);
							set_score_of_team(gameboard, team_index, score+1);
						}
					}
				}
				else if (bet == 1) { // Victoire
					score = get_score_of_team(gameboard, best_team);
					set_score_of_team(gameboard, best_team, score+1);
				}
			}
		}

		// Cartes sur la table misent de côté

		for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
			joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
			nb_card = get_number_of_played_cards(joueuse);
			for (int j = 0; j < nb_card; j++) {
				played_card = get_played_card(joueuse, j);
				remove_card_from_hand(joueuse, played_card);
				remove_played_card(joueuse, played_card);
				add_out_of_game_card(gameboard, played_card);
			}
		}
	}

	display_end_game(gameboard);

	for (int i = 0; i < NB_CARD; i++) free_card(deck[i]);
	free(deck);


	for (int i = 0; i < (NB_PLAYER_IN_TEAM*NB_TEAM); i++) {
		joueuse = get_player(gameboard, (i/2)%2, i%2); // comptage binaire jusqu'à 4 pour itérer sur les player
		free_player(joueuse);
	}
	free_board(gameboard);

	return 0;
}


/**
 * Shuffles a deck of cards
 */
void mix_cards(card *deck) {
	int card_left = NB_CARD;
	int swap_index;
	for (int i = 0; i < NB_CARD-1; i++) {
		swap_index = i + rand()%card_left;
		swap(&(deck[i]), &(deck[swap_index]));
		card_left--;
	}
}

void swap(card *a, card *b) {
	card tmp = *a;
	*a = *b;
	*b = tmp;
}