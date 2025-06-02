#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"
#include "aggressive.h"

#define NB_RUNS 10
#define NB_PLAYERS_PER_TEAM 2
#define HAND_SIZE 4

// Structure to hold the result of a single game simulation
typedef struct {
    double antimirroir_time_ms;
    int antimirroir_win;
    int cards_played_by_antimirroir;
} GameResult;

void shuffle(card* deck, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

GameResult simulate_game(int nb_rounds) {
    board gameboard = create_board();
    add_team(gameboard);
    add_team(gameboard);

    player antimirroir_players[NB_PLAYERS_PER_TEAM];
    player aggressive_players[NB_PLAYERS_PER_TEAM];

    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        antimirroir_players[i] = create_player();
        aggressive_players[i] = create_player();
        add_player_to_team(gameboard, 0, antimirroir_players[i]);
        add_player_to_team(gameboard, 1, aggressive_players[i]);
    }

    int total_players = NB_PLAYERS_PER_TEAM * 2;
    int total_cards = HAND_SIZE * total_players;
    card* deck = malloc(sizeof(card) * total_cards);

    for (int i = 0; i < total_cards / 2; i++) {
        deck[i] = create_card();
        set_value(deck[i], 1);
    }
    for (int i = total_cards / 2; i < total_cards; i++) {
        deck[i] = create_card();
        set_value(deck[i], 2);
    }

    shuffle(deck, total_cards);

    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            add_card_to_hand(antimirroir_players[i], deck[i * HAND_SIZE + j]);
            add_card_to_hand(aggressive_players[i], deck[(NB_PLAYERS_PER_TEAM + i) * HAND_SIZE + j]);
        }
    }

    free(deck);

    int team0_round_wins = 0;
    double total_time_ms = 0;
    int antimirroir_card_count = 0;

    for (int round = 0; round < nb_rounds; round++) {
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            clock_t start = clock();
            int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

            int aggressive_card_index = aggressive(aggressive_players[i], 2);

            if (antimirroir_card_index < 0 || antimirroir_card_index >= get_size_of_hand(antimirroir_players[i])) continue;
            if (aggressive_card_index < 0 || aggressive_card_index >= get_size_of_hand(aggressive_players[i])) continue;

            card antimirroir_card = get_card_in_hand(antimirroir_players[i], antimirroir_card_index);
            card aggressive_card = get_card_in_hand(aggressive_players[i], aggressive_card_index);

            remove_card_from_hand(antimirroir_players[i], antimirroir_card);
            play_card(antimirroir_players[i], antimirroir_card);
            antimirroir_card_count++;

            remove_card_from_hand(aggressive_players[i], aggressive_card);
            play_card(aggressive_players[i], aggressive_card);

            int score_antimirroir = get_value(antimirroir_card);
            int score_aggressive = get_value(aggressive_card);

            if (score_antimirroir > score_aggressive) {
                team0_round_wins++;
            }
        }
    }

    int antimirroir_win = (team0_round_wins > (nb_rounds * NB_PLAYERS_PER_TEAM) / 2) ? 1 : 0;

    free_board(gameboard);

    GameResult result;
    result.antimirroir_time_ms = total_time_ms;
    result.antimirroir_win = antimirroir_win;
    result.cards_played_by_antimirroir = antimirroir_card_count;
    return result;
}

int main() {
    srand(time(NULL));
    FILE *fp = fopen("results_exp2.csv", "w");
    if (!fp) {
        perror("Failed to open results_exp2.csv");
        return 1;
    }

    fprintf(fp, "rounds,run,antimirroir_win,total_time_ms,cards_played\n");

    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game(rounds);
            fprintf(fp, "%d,%d,%d,%.2f,%d\n", rounds, run, res.antimirroir_win, res.antimirroir_time_ms, res.cards_played_by_antimirroir);
        }
    }

    fclose(fp);
    printf("Results written to results_exp2.csv\n");
    return 0;
}
