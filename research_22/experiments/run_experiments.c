#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"
#include "aggressive.h"

#define NB_RUNS 10

// Structure to hold the result of a single game simulation
typedef struct {
    double antimirroir_time_ms;
    int antimirroir_win;
    int cards_played_by_antimirroir;
} GameResult;

GameResult simulate_game(int nb_rounds) {
    board gameboard = create_board();
    add_team(gameboard);
    add_team(gameboard);

    player antimirroir_player = create_player();
    player aggressive_player = create_player();

    add_player_to_team(gameboard, 0, antimirroir_player);
    add_player_to_team(gameboard, 1, aggressive_player);

    int hand_size = 4;
    for (int i = 0; i < hand_size; i++) {
        card c = create_card();
        int val = (rand() % 2) + 1;
        set_value(c, val);
        add_card_to_hand(antimirroir_player, c);
    }
    for (int i = 0; i < hand_size; i++) {
        card c = create_card();
        int val = (rand() % 2) + 1;
        set_value(c, val);
        add_card_to_hand(aggressive_player, c);
    }

    int team0_round_wins = 0;
    double total_time_ms = 0;
    int antimirroir_card_count = 0;

    for (int round = 0; round < nb_rounds; round++) {
        clock_t start = clock();
        clock_t end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;


        start = clock();
        int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_player, 1);
        end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        int aggressive_card_index = aggressive(aggressive_player, 2);

        if (antimirroir_card_index < 0 || antimirroir_card_index >= get_size_of_hand(antimirroir_player)) continue;
        if (aggressive_card_index < 0 || aggressive_card_index >= get_size_of_hand(aggressive_player)) continue;

        card antimirroir_card = get_card_in_hand(antimirroir_player, antimirroir_card_index);
        card aggressive_card = get_card_in_hand(aggressive_player, aggressive_card_index);

        remove_card_from_hand(antimirroir_player, antimirroir_card);
        play_card(antimirroir_player, antimirroir_card);
        antimirroir_card_count++;

        remove_card_from_hand(aggressive_player, aggressive_card);
        play_card(aggressive_player, aggressive_card);

        int score_antimirroir = get_value(antimirroir_card);
        int score_aggressive = get_value(aggressive_card);

        if (score_antimirroir > score_aggressive) {
            team0_round_wins++;
        }
    }

    int antimirroir_win = (team0_round_wins > nb_rounds / 2) ? 1 : 0;

    free_board(gameboard);

    GameResult result;
    result.antimirroir_time_ms = total_time_ms;
    result.antimirroir_win = antimirroir_win;
    result.cards_played_by_antimirroir = antimirroir_card_count;
    return result;
}

int main() {
    srand(time(NULL));
    FILE *fp = fopen("results_exp1.csv", "w");
    if (!fp) {
        perror("Failed to open results_exp1.csv");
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
    printf("[✔] Results written to results_exp1.csv\n");
    return 0;
}
