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
    double aggressive_time_ms;          // Total time taken by aggressive decision calls (in milliseconds)
    int antimirroir_win;                // 1 if antimirroir team won the game, 0 otherwise
    int aggressive_win;                 // 1 if aggressiv**************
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
    double total_time_ms_antimirroir = 0;
    double total_time_ms_aggressive = 0;
    int antimirroir_card_count = 0;

    for (int round = 0; round < nb_rounds; round++) {
        // Time Antimirroir player's first bet
        clock_t start = clock();
        int bet = antimirroir(gameboard, 0, antimirroir_player, 1);
        clock_t end = clock();
        total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        set_slate(antimirroir_player, bet);
        printf("anti bet 1: %d\n", bet);

        // Aggressive player's first bet
        start = clock();
        bet = aggressive(aggressive_player, 0);
        end = clock();
        total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
        printf("aggr bet 1: %d\n", bet);
        set_slate(aggressive_player, bet);



        // Time Antimirroir player's second bet
        start = clock();
        bet = antimirroir(gameboard, 1, antimirroir_player, 1);
        end = clock();
        total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

        set_slate(antimirroir_player, bet);
        printf("anti bet 2: %d\n", bet);

        // Aggressive player's second bet
        start = clock();
        bet = aggressive(aggressive_player, 0);
        end = clock();
        total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
        printf("aggr bet 2: %d\n", bet);
        set_slate(aggressive_player, bet);



        // Time Antimirroir player's decision 
        start = clock();
        int card_amount_antimirroir = antimirroir(gameboard, 2, antimirroir_player, 1);
        end = clock();
        total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
        printf("anti nb card: %d\n", card_amount_antimirroir);

        // Aggressive player's decision
        start = clock();
        int card_amount_aggressive = aggressive(aggressive_player, 1);
        end = clock();
        total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
        printf("aggr nb card: %d\n", card_amount_aggressive);

        // Time the antimirroir strategy's decision
        for (int card_index = 0; card_index < card_amount_antimirroir; card_index++) {
            start = clock();
            int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_player, 1);
            end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

            card curr_card = get_card_in_hand(antimirroir_player, antimirroir_card_index);
            remove_card_from_hand(antimirroir_player, curr_card);
            play_card(antimirroir_player, curr_card);
            antimirroir_card_count++;
            printf("anti card: %d, %d\n", get_card_id(curr_card), get_value(curr_card));
        }

        // Aggressive player strategy's decision
        for (int card_index = 0; card_index < card_amount_aggressive; card_index++) {
            // Time the aggressive strategy's decision
            start = clock();
            int aggressive_card_index = aggressive(aggressive_player, 2);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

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
    int aggressive_win = (team1_correct_bets > team0_correct_bets) ? 1 : 0;

    // Clean up
    free_board(gameboard);
    free_player(antimirroir_player);
    free_player(aggressive_player);

    // Return metrics for this simulation run
    GameResult result;
    result.antimirroir_time_ms = total_time_ms_antimirroir;
    result.aggressive_time_ms = total_time_ms_aggressive;
    result.antimirroir_win = antimirroir_win;
    result.aggressive_win = aggressive_win;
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
    int hand_size = 2*nb_rounds;
    int total_cards = 2*2*hand_size;
    card* deck = malloc(sizeof(card) * total_cards);


    // Fill half of the deck with cards of value 1
    for (int i = 0; i < total_cards / 2; i++) {
        deck[i] = create_card();
        set_value(deck[i], 1);
    }

    // Fill the other half with cards of value 2
    for (int i = total_cards / 2; i < total_cards; i++) {
        deck[i] = create_card();
        set_value(deck[i], 2);
    }

    // Shuffle the full deck randomly
    shuffle(deck, total_cards);

    // Distribute the cards:
    // - First half to antimirroir players
    // - Second half to aggressive players
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        for (int j = 0; j < hand_size; j++) {
            add_card_to_hand(antimirroir_players[i], deck[i * hand_size + j]);
            add_card_to_hand(aggressive_players[i], deck[(NB_PLAYERS_PER_TEAM + i) * hand_size + j]);
        }
    }

    free(deck); // Deck can be freed after distribution

    // --- Simulate game rounds ---
    int team0_correct_bets = 0;
    int team1_correct_bets = 0;
    double total_time_ms_antimirroir = 0;
    double total_time_ms_aggressive = 0;
    int antimirroir_card_count = 0;

    // Each round, each player from each team plays once
    for (int round = 0; round < nb_rounds; round++) {
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            // Time the decision of the antimirroir strategy
            clock_t start = clock();
            int bet = antimirroir(gameboard, 0, antimirroir_players[i], 1);
            // int antimirroir_card_index = antimirroir(gameboard, 3, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            set_slate(antimirroir_players[i], bet);
            printf("antimirroir bet %d: %d\n", i + 1, bet);

            // aggressive player's bet
            start = clock();
            bet = aggressive(aggressive_players[i], 0);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive bet %d: %d\n", i + 1, bet);
            set_slate(aggressive_players[i], bet);
        }

        // Time the decision of the antimirroir strategy for the second bet
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            clock_t start = clock();
            int bet = antimirroir(gameboard, 1, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;  
            set_slate(antimirroir_players[i], bet);
            printf("antimirroir bet %d: %d\n", i + 1, bet);
            // aggressive player's second bet
            start = clock();
            bet = aggressive(aggressive_players[i], 0);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive bet %d: %d\n", i + 1, bet);
            set_slate(aggressive_players[i], bet);
        }

        
        // Time the decision of the antimirroir strategy for the number of cards to play
        // and the aggressive strategy
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            clock_t start = clock();
            int card_amount_antimirroir = antimirroir(gameboard, 2, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("antimirroir nb card %d: %d\n", i + 1, card_amount_antimirroir);

            // aggressive player's number of cards to play
            start = clock();
            int card_amount_aggressive = aggressive(aggressive_players[i], 1);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive nb card %d: %d\n", i + 1, card_amount_aggressive);

            // Time the antimirroir strategy's decision for each card to play
            for (int j = 0; j < card_amount_antimirroir; j++) {
                clock_t start = clock();
                int card_index = antimirroir(gameboard, 3, antimirroir_players[i], j);
                clock_t end = clock();
                total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

                card curr_card = get_card_in_hand(antimirroir_players[i], card_index);
                remove_card_from_hand(antimirroir_players[i], curr_card);
                play_card(antimirroir_players[i], curr_card);
                antimirroir_card_count++;
                printf("antimirroir card %d: %d, value: %d\n", i + 1, get_card_id(curr_card), get_value(curr_card));
            }

            // Aggressive player strategy's decision for each card to play
            for (int j = 0; j < card_amount_aggressive; j++) {
                // Time the aggressive strategy's decision
                clock_t start = clock();
                int card_index = aggressive(aggressive_players[i], 2);
                clock_t end = clock();
                total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

                card curr_card = get_card_in_hand(aggressive_players[i], card_index);
                remove_card_from_hand(aggressive_players[i], curr_card);
                play_card(aggressive_players[i], curr_card);
                printf("aggressive card %d: %d, value: %d\n", i + 1, get_card_id(curr_card), get_value(curr_card));
            }
        }
        // --- Determine the winner of the round ---
        int points = 0; // Points for team 0 (antimirroir) minus points for team 1 (aggressive)
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            // Calculate points for antimirroir players
            int card_count = get_number_of_played_cards(antimirroir_players[i]);
            for (int j = 0; j < card_count; j++) {
                card curr_card = get_played_card(antimirroir_players[i], j);
                points += get_value(curr_card);
                remove_card_from_hand(antimirroir_players[i], curr_card);
            }

            // Calculate points for aggressive players
            card_count = get_number_of_played_cards(aggressive_players[i]);
            for (int j = 0; j < card_count; j++) {
                card curr_card = get_played_card(aggressive_players[i], j);
                points -= get_value(curr_card);
                remove_card_from_hand(aggressive_players[i], curr_card);
            }

            printf("points after player %d: %d\n", i + 1, points);
        }
        printf("total points: %d\n", points);
        // Incrementing the number of round wins for team 0
        if (points == 0) continue; // No points, no winner

        for(int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            int bet = get_slate(antimirroir_players[i]);
            if (bet == -1 && points < 0) team0_correct_bets++; // antimirroir player won and bet on win
            if (bet == 1 && points > 0) team0_correct_bets++; // antimirroir player lost and bet on lose

            bet = get_slate(aggressive_players[i]);
            if (bet == -1 && points > 0) team1_correct_bets++; // aggressive player won and bet on win
            if (bet == 1 && points < 0) team1_correct_bets++; // aggressive player lost and bet on lose
        }
        printf("team 0 correct bets: %d, team 1 correct bets: %d\n", team0_correct_bets, team1_correct_bets);
        // ----------------------
            // --- End of round ---
    } 
    
    // Determine the overall winner based on the number of rounds won
    int antimirroir_round_wins = (team0_correct_bets > team1_correct_bets) ? 1 : 0;
    int aggressive_round_wins = (team1_correct_bets > team0_correct_bets) ? 1 : 0;

    // clean up
    free_board(gameboard);
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        free_player(antimirroir_players[i]);
        free_player(aggressive_players[i]);
    }

    // return metrics for this simulation run
    GameResult result;
    result.antimirroir_time_ms = total_time_ms_antimirroir;
    result.aggressive_time_ms = total_time_ms_aggressive;
    result.antimirroir_win = antimirroir_round_wins;
    result.aggressive_win = aggressive_round_wins;
    result.cards_played_by_antimirroir = antimirroir_card_count;
    return result;
}


// a third simulation function for Experiment 3 with 2 players per team but the deck is now filled with cards of value 1,2,3,4,5
GameResult simulate_game_3(int nb_rounds) {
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
    int hand_size = 2*nb_rounds;
    int total_cards = 2*2*hand_size;
    card* deck = malloc(sizeof(card) * total_cards);

    // Fill half of the deck with cards of value 1
    for (int i = 0; i < total_cards / 5; i++) {
        deck[i] = create_card();
        set_value(deck[i], 1);
    }

    // Fill a quarter of the deck with cards of value 2
    for (int i = total_cards / 5; i < total_cards / 5 * 2; i++) {
        deck[i] = create_card();
        set_value(deck[i], 2);
    }

    // Fill a quarter of the deck with cards of value 3
    for (int i = total_cards / 5 * 2; i < total_cards / 5 * 3; i++) {
        deck[i] = create_card();
        set_value(deck[i], 3);
    }

    // Fill a quarter of the deck with cards of value 4
    for (int i = total_cards / 5 * 3; i < total_cards / 5 * 4; i++) {
        deck[i] = create_card();
        set_value(deck[i], 4);
    }

    // Fill the last quarter of the deck with cards of value 5
    for (int i = total_cards / 5 * 4; i < total_cards; i++) {
        deck[i] = create_card();
        set_value(deck[i], 5);
    }
    // Shuffle the full deck randomly
    shuffle(deck, total_cards);

    // Distribute the cards:
    // - First half to antimirroir players  
    // - Second half to aggressive players
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        for (int j = 0; j < hand_size; j++) {
            add_card_to_hand(antimirroir_players[i], deck[i * hand_size + j]);
            add_card_to_hand(aggressive_players[i], deck[(NB_PLAYERS_PER_TEAM + i) * hand_size + j]);
        }
    }

    free(deck); // Deck can be freed after distribution

    // --- Simulate game rounds ---
    int team0_correct_bets = 0;
    int team1_correct_bets = 0; 
    double total_time_ms_antimirroir = 0;
    double total_time_ms_aggressive = 0;
    int antimirroir_card_count = 0;

    // Each round, each player from each team plays once
    for (int round = 0; round < nb_rounds; round++) {
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            // Time the decision of the antimirroir strategy
            clock_t start = clock();
            int bet = antimirroir(gameboard, 0, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            set_slate(antimirroir_players[i], bet);
            printf("antimirroir bet %d: %d\n", i + 1, bet);

            // aggressive player's bet
            start = clock();
            bet = aggressive(aggressive_players[i], 0);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive bet %d: %d\n", i + 1, bet);
            set_slate(aggressive_players[i], bet);
        }

        // Time the decision of the antimirroir strategy for the second bet
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            clock_t start = clock();
            int bet = antimirroir(gameboard, 1, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;  
            set_slate(antimirroir_players[i], bet);
            printf("antimirroir bet %d: %d\n", i + 1, bet);
            // aggressive player's second bet
            start = clock();
            bet = aggressive(aggressive_players[i], 0);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive bet %d: %d\n", i + 1, bet);
            set_slate(aggressive_players[i], bet);
        }

        
        // Time the decision of the antimirroir strategy for the number of cards to play
        // and the aggressive strategy
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            clock_t start = clock();
            int card_amount_antimirroir = antimirroir(gameboard, 2, antimirroir_players[i], 1);
            clock_t end = clock();
            total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("antimirroir nb card %d: %d\n", i + 1, card_amount_antimirroir);

            // aggressive player's number of cards to play
            start = clock();
            int card_amount_aggressive = aggressive(aggressive_players[i], 1);
            end = clock();
            total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
            printf("aggressive nb card %d: %d\n", i + 1, card_amount_aggressive);

            // Time the antimirroir strategy's decision for each card to play
            for (int j = 0; j < card_amount_antimirroir; j++) {
                clock_t start = clock();
                int card_index = antimirroir(gameboard, 3, antimirroir_players[i], j);
                clock_t end = clock();
                total_time_ms_antimirroir += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

                card curr_card = get_card_in_hand(antimirroir_players[i], card_index);
                remove_card_from_hand(antimirroir_players[i], curr_card);
                play_card(antimirroir_players[i], curr_card);
                antimirroir_card_count++;
                printf("antimirroir card %d: %d, value: %d\n", i + 1, get_card_id(curr_card), get_value(curr_card));
            }

            // Aggressive player strategy's decision for each card to play
            for (int j = 0; j < card_amount_aggressive; j++) {
                clock_t start = clock();
                int card_index = aggressive(aggressive_players[i], 2);
                clock_t end = clock();
                total_time_ms_aggressive += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

                card curr_card = get_card_in_hand(aggressive_players[i], card_index);
                remove_card_from_hand(aggressive_players[i], curr_card);
                play_card(aggressive_players[i], curr_card);
                printf("aggressive card %d: %d, value: %d\n", i + 1, get_card_id(curr_card), get_value(curr_card));
            }
        }
        // --- Determine the winner of the round ---
        int points = 0; // Points for team 0 (antimirroir) minus points for team 1 (aggressive)
        for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            // Calculate points for antimirroir players
            int card_count = get_number_of_played_cards(antimirroir_players[i]);
            for (int j = 0; j < card_count; j++) {
                card curr_card = get_played_card(antimirroir_players[i], j);
                points += get_value(curr_card);
                remove_card_from_hand(antimirroir_players[i], curr_card);
            }

            // Calculate points for aggressive players
            card_count = get_number_of_played_cards(aggressive_players[i]);
            for (int j = 0; j < card_count; j++) {
                card curr_card = get_played_card(aggressive_players[i], j);
                points -= get_value(curr_card);
                remove_card_from_hand(aggressive_players[i], curr_card);
            }

            printf("points after player %d: %d\n", i + 1, points);
        }
        printf("total points: %d\n", points);
        // Incrementing the number of round wins for team 0 
        if (points == 0) continue; // No points, no winner

        for(int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
            int bet = get_slate(antimirroir_players[i]);
            if (bet == -1 && points < 0) team0_correct_bets++; // antimirroir player won and bet on win
            if (bet == 1 && points > 0) team0_correct_bets++; // antimirroir player lost and bet on lose

            bet = get_slate(aggressive_players[i]);
            if (bet == -1 && points > 0) team1_correct_bets++; // aggressive player won and bet on win
            if (bet == 1 && points < 0) team1_correct_bets++; // aggressive player lost and bet on lose
        }
        printf("team 0 correct bets: %d, team 1 correct bets: %d\n", team0_correct_bets, team1_correct_bets);
        // ----------------------
            // --- End of round ---
    }

    // Determine the overall winner based on the number of rounds won
    int antimirroir_round_wins = (team0_correct_bets > team1_correct_bets) ? 1 : 0;
    int aggressive_round_wins = (team1_correct_bets > team0_correct_bets) ? 1 : 0; 

    // clean up
    free_board(gameboard);
    for (int i = 0; i < NB_PLAYERS_PER_TEAM; i++) {
        free_player(antimirroir_players[i]);
        free_player(aggressive_players[i]);
    }

    // return metrics for this simulation run
    GameResult result;
    result.antimirroir_time_ms = total_time_ms_antimirroir;
    result.aggressive_time_ms = total_time_ms_aggressive;
    result.antimirroir_win = antimirroir_round_wins;
    result.aggressive_win = aggressive_round_wins;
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
    fprintf(fp, "rounds, run, antimirroir_win, aggressive_win, total_time_ms_antimirroir, total_time_ms_aggressive, cards_played\n");

    // Run multiple simulations with different numbers of rounds
    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game(rounds); // Simulate one game
            fprintf(fp, "%6d, %3d, %15d, %14d, %25.2f, %24.2f, %12d\n",
                    rounds, run, res.antimirroir_win, res.aggressive_win,
                    res.antimirroir_time_ms, res.aggressive_time_ms, res.cards_played_by_antimirroir);
        }
    }

    fclose(fp); // Close file for Experiment 1
    printf("Results written to results_exp1.csv\n");

    // --- EXPERIMENT 2 ---

    srand(time(NULL)); // Re-seed

    // Open CSV file for writing Experiment 2 results
    FILE *fp2 = fopen("results_exp2.csv", "w");
    if (!fp2) {
        perror("Failed to open results_exp2.csv");
        return 1;
    }

    // Write CSV header
    fprintf(fp2, "rounds, run, antimirroir_win, aggressive_win, total_time_ms_antimirroir, total_time_ms_aggressive, cards_played\n");

    // Run simulations for the second experiment (2 players per team)
    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game_2(rounds); // Simulate one game
            fprintf(fp2, "%6d, %3d, %15d, %14d, %25.2f, %24.2f, %12d\n",
                    rounds, run, res.antimirroir_win, res.aggressive_win,
                    res.antimirroir_time_ms, res.aggressive_time_ms, res.cards_played_by_antimirroir);
        }
    }

    fclose(fp2); // Close file for Experiment 2
    printf("Results written to results_exp2.csv\n");

    // --- EXPERIMENT 3 ---
    srand(time(NULL)); // Re-seed
    
    // Open CSV file for writing Experiment 3 results
    FILE *fp3 = fopen("results_exp3.csv", "w");
    if (!fp3) {
        perror("Failed to open results_exp3.csv");
        return 1;
    }

    // Write CSV header
    fprintf(fp3, "rounds, run, antimirroir_win, aggressive_win, total_time_ms_antimirroir, total_time_ms_aggressive, cards_played\n");

    // Run simulations for the third experiment (3 players per team)
    for (int rounds = 3; rounds <= 20; rounds++) {
        for (int run = 0; run < NB_RUNS; run++) {
            GameResult res = simulate_game_3(rounds); // Simulate one game
            fprintf(fp3, "%6d, %3d, %15d, %14d, %25.2f, %24.2f, %12d\n",
                    rounds, run, res.antimirroir_win, res.aggressive_win,
                    res.antimirroir_time_ms, res.aggressive_time_ms, res.cards_played_by_antimirroir);
        }
    }

    fclose(fp3); // Close file for Experiment 3
    printf("Results written to results_exp3.csv\n");

    return 0; // Exit successfully
}
