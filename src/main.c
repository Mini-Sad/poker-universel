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

int points_red[NB_TEAM] = {0};
int points_black[NB_TEAM] = {0};
int points_multi[NB_TEAM] = {0};


int main() {
	srand(time(NULL)); // Initialisation de la graine pour le mélange

	// Déclaration des variables
	board gameboard = create_board();
	card *deck = malloc(NB_CARD * sizeof(card));
	player *players = malloc(NB_TEAM * NB_PLAYER_IN_TEAM * sizeof(player));
	int *points = malloc((NB_TEAM+1) * sizeof(int)); // points stores the maximum points at index NB_TEAM

	card current_card; // to handle a card
	player current_player; // to handle a player
	int bet, nb_cards, best_team, tokens;


	// Initialisation des équipes
	for (int team_index = 0; team_index < NB_TEAM; team_index++) {
		add_team(gameboard);
		set_score_of_team(gameboard, team_index, 20*NB_PLAYER_IN_TEAM);
	}

	for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
		players[player_index] = create_player();
		add_player_to_team(gameboard, player_index%2, players[player_index]); // les joueuses avec i pair sont ensemble
	}

	// Initialisation des cartes
	int idx = 0;
    for (int val = 1; val <= 5; val++) {
    for (int i = 0; i < 2; i++) { 
        deck[idx] = create_card();
        set_value(deck[idx], val);
        set_card_color(deck[idx], RED);
        idx++;
    }
    for (int i = 0; i < 2; i++) { 
        deck[idx] = create_card();
        set_value(deck[idx], val);
        set_card_color(deck[idx], BLACK);
        idx++;
    }
  }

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

	free(deck);


	// Boucle de jeu
	for (int round = 0; round < NB_ROUND; round++) {
		display_board(gameboard);

		// Initialisation des points des équipes
		points[NB_TEAM] = -1;
		for (int team_index = 0; team_index < NB_TEAM; team_index++) {
			points[team_index] = 0;
		}

		// Premier pari des player
		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			tokens = get_tokens(current_player);
			
			display_message("Bets: Victoire:>0, Défaite:<0.");
			display_message("A bet greater than available tokens is an All-in.");
			bet = ask_gamble(current_player);

			while (bet == 0) {
				display_message("Invalid bet! You can only bet >0 for \"Victoire\" or <0 for \" Défaite\"!");
				display_message("A bet greater than available tokens is an All-in.");
				bet = ask_gamble(current_player);
			}

			// All-in mechanic
			if (bet > tokens) bet = tokens == 0 ? 1 : tokens;
			if (bet < -tokens) bet = tokens == 0 ? -1 : -tokens;
			
			// Temporary loss of tokens
			if (bet > 0) set_tokens(current_player, tokens == 0 ? 0 : tokens - bet);
			if (bet < 0) set_tokens(current_player, tokens == 0 ? 0 : tokens + bet);
			
			set_slate(current_player, bet);
			bet_color couleur= ask_bet_color();
			set_bet_color(current_player, couleur);
		}

		// Affichage des paris
		display_board(gameboard);

		// Deuxième pari des player
		for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
			current_player = get_player_by_id(player_index);
			tokens = get_tokens(current_player); 
			
			// Recovering the amount bet from the first gamble
			bet = get_slate(current_player);
			tokens = bet > 0 ? tokens + bet : tokens - bet;
			set_tokens(current_player, tokens);

			display_message("Bets: Victoire:>0, Défaite:<0.");
			display_message("A bet greater than available tokens is an All-in.");
			bet = ask_gamble(current_player);

			while (bet == 0) {
				display_message("Invalid bet! You can only bet >0 for \"Victoire\" or <0 for \" Défaite\"!");
				display_message("A bet greater than available tokens is an Al-in.");
				bet = ask_gamble(current_player);
			}

			// All-in mechanic
			if (bet > tokens) bet = tokens == 0 ? 1 : tokens;
			if (bet < -tokens) bet = tokens == 0 ? -1 : -tokens;
			
			// Temporary loss of tokens
			if (bet > 0) set_tokens(current_player, tokens == 0 ? 0 : tokens - bet);
			if (bet < 0) set_tokens(current_player, tokens == 0 ? 0 : tokens + bet);
			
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

		// Affichage des cartes jouées
		display_board(gameboard);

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
			} else if (points[NB_TEAM] < points[team_index]) {
				best_team = team_index;
				points[NB_TEAM] = points[team_index];
			}
		}

		// Scores des équipes
		for (int team_index = 0; team_index < NB_TEAM; team_index++) {
        for (int player_index = 0; player_index < NB_PLAYER_IN_TEAM; player_index++) {
        current_player = get_player(gameboard, team_index, player_index);
        int nb_played = get_number_of_played_cards(current_player);
        for (int card_index = 0; card_index < nb_played; card_index++) {
            card c = get_played_card(current_player, card_index);
            color col = get_card_color(c);
            int val = get_value(c);
            if (col == RED) points_red[team_index] += val;
            if (col == BLACK) points_black[team_index] += val;
            points_multi[team_index] += val;
        }
    }
}


        for (int player_index = 0; player_index < NB_PLAYER_IN_TEAM * NB_TEAM; player_index++) {
    current_player = get_player_by_id(player_index);
    int team = player_index / NB_PLAYER_IN_TEAM;
    bet_color couleur = get_bet_color(current_player);

    int my_points = 0, other_points = 0;
    if (couleur == BET_RED) {
        my_points = points_red[team];
        other_points = points_red[1-team];
    } else if (couleur == BET_BLACK) {
        my_points = points_black[team];
        other_points = points_black[1-team];
    } else { // multicolore
        my_points = points_multi[team];
        other_points = points_multi[1-team];
    }

    int victoire = (my_points > other_points) ? 1 : (my_points < other_points ? -1 : 0);

    bet = get_slate(current_player);
    tokens = get_tokens(current_player);

    if (bet > 0 && victoire == 1) tokens += 2*bet;
    if (bet < 0 && victoire == -1) tokens -= 2*bet;
    set_tokens(current_player, tokens);

    set_slate(current_player, 0);
}

// Updating the score of the team
		for(int team_index = 0; team_index < NB_TEAM; team_index++) {
			tokens = 0;

			for (int player_index = 0; player_index < NB_PLAYER_IN_TEAM; player_index++) {
				current_player = get_player(gameboard, team_index, player_index);
				tokens += get_tokens(current_player);
			}

			set_score_of_team(gameboard, team_index, tokens);
		}
	}
	
	display_end_game(gameboard);

	// Libération de la mémoire

	free_board(gameboard);

	for (int player_index = 0; player_index < (NB_PLAYER_IN_TEAM*NB_TEAM); player_index++) {
		current_player = get_player_by_id(player_index);
		free_player(current_player);
	}

	for (int card_index = 0; card_index < NB_CARD; card_index++) {
		current_card = get_card_by_id(card_index);
		free_card(current_card);
	}

	return 0;
}


