#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"
#include "aggressive.h"

#define NB_TEAMS 2
#define NB_PLAYERS_PER_TEAM 2
#define NB_CARDS 20
#define NB_RUNS 10
#define MIN_ROUNDS 3
#define MAX_ROUNDS 20

// Helper to create a deck with only 1s and 2s
void create_deck(card *deck) {
    for (int i = 0; i < NB_CARDS; i++) {
        deck[i] = create_card();
        set_value(deck[i], (i % 2) + 1); // alternate between 1 and 2
    }
}

// Simple shuffle
void shuffle_deck(card *deck) {
    for (int i = NB_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

int main() {
    srand(time(NULL));
    FILE *output = fopen("results_exp1.csv", "w");
    fprintf(output, "rounds,run,antimirroir_win,time_ms\n");

    for (int rounds = MIN_ROUNDS; rounds <= MAX_ROUNDS; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            clock_t start_time = clock();

            board gameboard = create_board();
            player p0 = create_player();
            player p1 = create_player();
            add_team(gameboard); // team 0
            add_team(gameboard); // team 1
            add_player_to_team(gameboard, 0, p0);
            add_player_to_team(gameboard, 1, p1);

            card deck[NB_CARDS];
            create_deck(deck);
            shuffle_deck(deck);

            // Distribute cards
            for (int i = 0; i < NB_CARDS; i++) {
                if (i % 2 == 0) add_card_to_hand(p0, deck[i]);
                else add_card_to_hand(p1, deck[i]);
            }

            // Play rounds
            for (int r = 0; r < rounds; r++) {
                // First bet
                set_slate(p0, antimirroir(gameboard, 0, p0, 1));
                set_slate(p1, aggressive(p1, 0));

                // Second bet
                set_slate(p0, antimirroir(gameboard, 1, p0, 1));
                set_slate(p1, aggressive(p1, 0));

                // Number of cards
                int nb_cards_0 = antimirroir(gameboard, 2, p0, 1);
                int nb_cards_1 = aggressive(p1, 1);

                for (int k = 0; k < nb_cards_0; k++) {
                    card c = get_card_in_hand(p0, antimirroir(gameboard, 3, p0, 1));
                    remove_card_from_hand(p0, c);
                    play_card(p0, c);
                }
                for (int k = 0; k < nb_cards_1; k++) {
                    card c = get_card_in_hand(p1, aggressive(p1, 2));
                    remove_card_from_hand(p1, c);
                    play_card(p1, c);
                }

                // Score count
                int score0 = 0, score1 = 0;
                int nb_played0 = get_number_of_played_cards(p0);
                int nb_played1 = get_number_of_played_cards(p1);
                for (int i = 0; i < nb_played0; i++) {
                    card c = get_played_card(p0, i);
                    score0 += get_value(c);
                }
                for (int i = 0; i < nb_played1; i++) {
                    card c = get_played_card(p1, i);
                    score1 += get_value(c);
                }

                if (score0 > score1) set_score_of_team(gameboard, 0, get_score_of_team(gameboard, 0) + 1);
                else if (score1 > score0) set_score_of_team(gameboard, 1, get_score_of_team(gameboard, 1) + 1);

                // Clear table
                while (get_number_of_played_cards(p0)) {
                    remove_played_card(p0, get_played_card(p0, 0));
                }
                while (get_number_of_played_cards(p1)) {
                    remove_played_card(p1, get_played_card(p1, 0));
                }
            }

            int antimirroir_won = get_score_of_team(gameboard, 0) > get_score_of_team(gameboard, 1) ? 1 : 0;
            double elapsed = (double)(clock() - start_time) * 1000.0 / CLOCKS_PER_SEC;
            fprintf(output, "%d,%d,%d,%.2f\n", rounds, run, antimirroir_won, elapsed);

            // Cleanup
            // for (int i = 0; i < NB_CARDS; i++) free_card(deck[i]);
            // free_player(p0);
            // free_player(p1);
            free_board(gameboard);
        }
    }

    fclose(output);
    printf("[✔] Experiment completed: results written to results_exp1.csv\n");
    return 0;
}
