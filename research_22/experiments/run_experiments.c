#include <stdio.h>      // For file I/O operations (fopen, fprintf, etc.)
#include <stdlib.h>     // For general utilities (malloc, rand, etc.)
#include <time.h>       // For measuring execution time and seeding randomness

// Project-specific headers for managing the game
#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"    // Contains the antimirroir strategy function
#include "aggressive.h"     // Contains the aggressive strategy function

// Constants for experimentation
#define NB_RUNS 10              // Number of repetitions for each setting (averaging)
#define NB_PLAYERS_PER_TEAM 2   // Number of players in each team (for Experiment 2)
#define HAND_SIZE 5             // Number of cards each player receives
#define TOTAL_CARDS 20           // Total number of cards in the deck (10 of value 1 and 10 of value 2)

// Structure to store the result of one game simulation
typedef struct {
    double antimirroir_time_ms;         // Total time taken by antimirroir decision calls (in milliseconds)
    int antimirroir_win;                // 1 if antimirroir team won the game, 0 otherwise
    int cards_played_by_antimirroir;    // Number of cards played by antimirroir-controlled players
} GameResult;

// Utility function to randomly shuffle an array of cards using Fisher-Yates algorithm
void shuffle(card* deck, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);  // Pick random index
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

GameResult simulate_game(int nb_rounds) {
    // --- Initialization of game state ---
    board gameboard = create_board();
    add_team(gameboard);  // Team 0
    add_team(gameboard);  // Team 1

    // Create one player per team
    player antimirroir_player = create_player();   // Team 0 uses antimirroir strategy
    player aggressive_player = create_player();    // Team 1 uses aggressive strategy

    // Add players to respective teams
    add_player_to_team(gameboard, 0, antimirroir_player);
    add_player_to_team(gameboard, 1, aggressive_player);

    // Prepare and initialize deck with balanced 1s and 2s
    int hand_size = 2*nb_rounds;
    int total_cards = 2*hand_size;
    card* deck = malloc(sizeof(card) * total_cards);

    for (int i = 0; i < hand_size; i++) {
        deck[i] = create_card();
        set_value(deck[i], 1);
    }
    for (int i = hand_size; i < total_cards; i++) {
        deck[i] = create_card();
        set_value(deck[i], 2);
    }

    shuffle(deck, total_cards);  // Shuffle the full deck before distribution

    // Give the first 5 cards to antimirroir, the rest to aggressive
    for (int i = 0; i < hand_size; i++) {
        add_card_to_hand(antimirroir_player, deck[i]);
    }
    for (int i = hand_size; i < total_cards; i++) {
        add_card_to_hand(aggressive_player, deck[i]);
    }

    free(deck); // deck array is no longer needed (cards are now owned by players)

    // --- Simulation of game rounds ---
    int team0_correct_bets = 0;
    int team1_correct_bets = 0;
    double total_time_ms = 0;
    int antimirroir_card_count = 0;

    for (int round = 0; round < nb_rounds; round++) {
        // Time Antimirroir player's first bet
        clock_t start = clock();
        int bet = antimirroir(gameboard, 0, antimirroir_player, 1);
        clock_t end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        set_slate(antimirroir_player, bet);
        printf("anti bet 1: %d\n", bet);

        // Aggressive player's first bet
        bet = aggressive(aggressive_player, 0);
        printf("aggr bet 1: %d\n", bet);
        set_slate(aggressive_player, bet);



        // Time Antimirroir player's second bet
        start = clock();
        bet = antimirroir(gameboard, 1, antimirroir_player, 1);
        end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        set_slate(antimirroir_player, bet);
        printf("anti bet 2: %d\n", bet);

        // Aggressive player's second bet
        bet = aggressive(aggressive_player, 0);
        printf("aggr bet 2: %d\n", bet);
        set_slate(aggressive_player, bet);



        // Time Antimirroir player's decision 
        start = clock();
        int card_amount_antimirroir = antimirroir(gameboard, 2, antimirroir_player, 1);
        end = clock();
        total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
        printf("anti nb card: %d\n", card_amount_antimirroir);

        // Aggressive player's decision
        int card_amount_aggressive = aggressive(aggressive_player, 1);
        printf("aggr nb card: %d\n", card_amount_aggressive);

        // Time the antimirroir strategy's decision
        for (int card_index = 0; card_index < card_amount_antimirroir; card_index++) {
            start = clock();
            int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_player, 1);
            end = clock();
            total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

            card curr_card = get_card_in_hand(antimirroir_player, antimirroir_card_index);
            remove_card_from_hand(antimirroir_player, curr_card);
            play_card(antimirroir_player, curr_card);
            printf("anti card: %d, %d\n", get_card_id(curr_card), get_value(curr_card));
        }

        // Aggressive player strategy's decision
        for (int card_index = 0; card_index < card_amount_aggressive; card_index++) {
            int aggressive_card_index = aggressive(aggressive_player, 2);
            card curr_card = get_card_in_hand(aggressive_player, aggressive_card_index);
            remove_card_from_hand(aggressive_player, curr_card);
            play_card(aggressive_player, curr_card);
            printf("aggr card: %d, %d\n", get_card_id(curr_card), get_value(curr_card));
        }

        // Determine the winner of the round
        int points = 0; // add antimirroir_player points, substract aggressive_player points
        int card_count = get_number_of_played_cards(antimirroir_player);
        for (int card_index = 0; card_index < card_count; card_index++) {
            card curr_card = get_played_card(antimirroir_player, 0);
            points += get_value(curr_card);
            remove_card_from_hand(antimirroir_player, curr_card);
        }

        card_count = get_number_of_played_cards(aggressive_player);
        for (int card_index = 0; card_index < card_count; card_index++) {
            card curr_card = get_played_card(aggressive_player, 0);
            points -= get_value(curr_card);
            remove_card_from_hand(aggressive_player, curr_card);
        }

        printf("points: %d\n", points);
        // Incrementing the number of correct bets
        if (points == 0) continue;

        bet = get_slate(antimirroir_player);
        if (bet == -1 && points < 0) team0_correct_bets++; // antimirroir player won and bet on win
        if (bet == 1 && points > 0) team0_correct_bets++; // antimirroir player lost and bet on lose

        bet = get_slate(aggressive_player);
        if (bet == -1 && points > 0) team1_correct_bets++; // aggressive player won and bet on win
        if (bet == 1 && points < 0) team1_correct_bets++; // aggressive player lost and bet on lose

        printf("anti:%d,     aggr: %d\n", team0_correct_bets, team1_correct_bets);
    }

    printf("\n");

    // Determine overall winner based on number of rounds won
    int antimirroir_win = (team0_correct_bets > team1_correct_bets) ? 1 : 0;

    // Clean up
    free_board(gameboard);

    // Return metrics for this simulation run
    GameResult result;
    result.antimirroir_time_ms = total_time_ms;
    result.antimirroir_win = antimirroir_win;
    result.cards_played_by_antimirroir = antimirroir_card_count;
    return result;
}


GameResult simulate_game_2(int nb_rounds) {
    // --- Initialize the game board and teams ---
    board gameboard = create_board();
    add_team(gameboard); // Team 0 (antimirroir)
    add_team(gameboard); // Team 1 (aggressive)

    // Declare players: 2 per team
    player antimirroir_players[NB_PLAYERS_PER_TEAM];
    player aggressive_players[NB_PLAYERS_PER_TEAM];

    // Create and assign players to their respective teams
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        antimirroir_players[i] = create_player();
        aggressive_players[i] = create_player();
        add_player_to_team(gameboard, 0, antimirroir_players[i]);
        add_player_to_team(gameboard, 1, aggressive_players[i]);
    }

    // --- Deck creation and distribution ---
    card* deck = malloc(sizeof(card) * TOTAL_CARDS);

    // Fill half of the deck with cards of value 1
    for (int i = 0; i < TOTAL_CARDS / 2; i++) {
        deck[i] = create_card();
        set_value(deck[i], 1);
    }

    // Fill the other half with cards of value 2
    for (int i = TOTAL_CARDS / 2; i < TOTAL_CARDS; i++) {
        deck[i] = create_card();
        set_value(deck[i], 2);
    }

    // Shuffle the full deck randomly
    shuffle(deck, TOTAL_CARDS);

    // Distribute the cards:
    // - First half to antimirroir players
    // - Second half to aggressive players
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            add_card_to_hand(antimirroir_players[i], deck[i * HAND_SIZE + j]);
            add_card_to_hand(aggressive_players[i], deck[(NB_PLAYERS_PER_TEAM + i) * HAND_SIZE + j]);
        }
    }

    free(deck); // Deck can be freed after distribution

    // --- Simulate game rounds ---
    int team0_round_wins = 0;
    double total_time_ms = 0;
    int antimirroir_card_count = 0;

    // Each round, each player from each team plays once
    for (int round = 0; round < nb_rounds; round++) {
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            // Time the decision of the antimirroir strategy
            clock_t start = clock();
            int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

            // Get decision from aggressive strategy
            int aggressive_card_index = aggressive(aggressive_players[i], 2);

            // Validate card indexes before proceeding
            if (antimirroir_card_index < 0 || antimirroir_card_index >= get_size_of_hand(antimirroir_players[i])) continue;
            if (aggressive_card_index < 0 || aggressive_card_index >= get_size_of_hand(aggressive_players[i])) continue;

            // Retrieve and play selected cards
            card antimirroir_card = get_card_in_hand(antimirroir_players[i], antimirroir_card_index);
            card aggressive_card = get_card_in_hand(aggressive_players[i], aggressive_card_index);

            remove_card_from_hand(antimirroir_players[i], antimirroir_card);
            play_card(antimirroir_players[i], antimirroir_card);
            antimirroir_card_count++;

            remove_card_from_hand(aggressive_players[i], aggressive_card);
            play_card(aggressive_players[i], aggressive_card);

            // Compare the card values
            int score_antimirroir = get_value(antimirroir_card);
            int score_aggressive = get_value(aggressive_card);

            if (score_antimirroir > score_aggressive) {
                team0_round_wins++;
            }
        }
    }

    // Determine if team 0 won the majority of duels
    int antimirroir_win = (team0_round_wins > (nb_rounds * NB_PLAYERS_PER_TEAM) / 2) ? 1 : 0;

    free_board(gameboard); // Clean up

    // Return performance data
    GameResult result;
    result.antimirroir_time_ms = total_time_ms;
    result.antimirroir_win = antimirroir_win;
    result.cards_played_by_antimirroir = antimirroir_card_count;
    return result;
}


int main() {
    // Seed the random number generator for variability
    srand(time(NULL));

    // --- EXPERIMENT 1 ---

    // Open CSV file for writing Experiment 1 results
    FILE *fp = fopen("results_exp1.csv", "w");
    if (!fp) {
        perror("Failed to open results_exp1.csv");
        return 1;
    }

    // Write CSV header
    fprintf(fp, "rounds, run, antimirroir_win, total_time_ms, cards_played\n");

    // Run multiple simulations with different numbers of rounds
    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game(rounds); // Simulate one game
            fprintf(fp, "%6d, %3d, %15d, %12.2f, %12d\n",
                    rounds, run, res.antimirroir_win,
                    res.antimirroir_time_ms, res.cards_played_by_antimirroir);
        }
    }

    fclose(fp); // Close file for Experiment 1
    printf("Results written to results_exp1.csv\n");

    // // --- EXPERIMENT 2 ---

    // srand(time(NULL)); // Re-seed

    // // Open CSV file for writing Experiment 2 results
    // FILE *fp2 = fopen("results_exp2.csv", "w");
    // if (!fp2) {
    //     perror("Failed to open results_exp2.csv");
    //     return 1;
    // }

    // // Write CSV header
    // fprintf(fp2, "rounds,run,antimirroir_win,total_time_ms,cards_played\n");

    // // Run simulations for the second experiment (2 players per team)
    // for (int rounds = 3; rounds <= 20; rounds++) {
    //     for (int run = 0; run < NB_RUNS; run++) {
    //         GameResult res = simulate_game_2(rounds); // Simulate one game with teams of 2
    //         fprintf(fp2, "%d,%d,%d,%.2f,%d\n",
    //                 rounds, run, res.antimirroir_win,
    //                 res.antimirroir_time_ms, res.cards_played_by_antimirroir);
    //     }
    // }

    // fclose(fp2); // Close file for Experiment 2
    // printf("Results written to results_exp2.csv\n");

    return 0; // Exit successfully
}
