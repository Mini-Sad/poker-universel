#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"
#include "aggressive.h"   // Provides aggressive() function

#define NB_RUNS 10

// Structure to hold the result of a single game simulation
typedef struct {
    double antimirroir_time_ms; // Total time for antimirroir decisions (in milliseconds)
    int antimirroir_win;        // 1 if team 0 (antimirroir) wins the game, 0 otherwise
} GameResult;

// This function simulates a single game with a given number of rounds
GameResult simulate_game(int nb_rounds) {
    // Create board and add 2 teams
    board gameboard = create_board();
    add_team(gameboard); // Team 0: antimirroir strategy
    add_team(gameboard); // Team 1: aggressive strategy

    // Create players
    player antimirroir_player = create_player();
    player aggressive_player = create_player();

    // Add players to respective teams
    add_player_to_team(gameboard, 0, antimirroir_player);
    add_player_to_team(gameboard, 1, aggressive_player);

    // Give each player a hand of 4 cards with values 1 or 2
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

    // Simulate each round
    for (int round = 0; round < nb_rounds; round++) {
        // --- Antimirroir decision (bet) ---
        clock_t start = clock();
        // Mode 0 is used for the first bet (as per antimirroir specification)
        int antimirroir_bet = antimirroir(gameboard, 0, antimirroir_player, 1);
        clock_t end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        // --- Aggressive player's bet (not measured) ---
        int aggressive_bet = aggressive(aggressive_player, 0);

        // --- Antimirroir decision (card selection) ---
        start = clock();
        // Mode 3 for card selection
        int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_player, 1);
        end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        // --- Aggressive player's card selection (mode 2) ---
        int aggressive_card_index = aggressive(aggressive_player, 2);

        // Get the chosen cards (assuming valid indices) 
        card antimirroir_card = get_card_in_hand(antimirroir_player, antimirroir_card_index);
        card aggressive_card = get_card_in_hand(aggressive_player, aggressive_card_index);

        // Remove and play the chosen cards
        remove_card_from_hand(antimirroir_player, antimirroir_card);
        play_card(antimirroir_player, antimirroir_card);
        remove_card_from_hand(aggressive_player, aggressive_card);
        play_card(aggressive_player, aggressive_card);

        // Compute round scores: here, simply using the value of the played card
        int score_antimirroir = get_value(antimirroir_card);
        int score_aggressive = get_value(aggressive_card);

        if (score_antimirroir > score_aggressive) {
            team0_round_wins++;
        }
        // (Tie or loss: do nothing. More complex scoring could be implemented.)
    }

    // Determine game outcome: if antimirroir's team wins more than half the rounds, they win the game.
    int antimirroir_win = (team0_round_wins > nb_rounds / 2) ? 1 : 0;

    // Clean up: free board, which frees players and cards.
    free_board(gameboard);

    GameResult result;
    result.antimirroir_time_ms = total_time_ms;
    result.antimirroir_win = antimirroir_win;
    return result;
}

int main() {
    srand(time(NULL));

    // Output CSV header
    printf("rounds,run,antimirroir_win,total_time_ms\n");

    // For each game configuration (rounds varying from 3 to 20)
    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game(rounds);
            printf("%d,%d,%d,%.2f\n", rounds, run, res.antimirroir_win, res.antimirroir_time_ms);
        }
    }
    return 0;
}
