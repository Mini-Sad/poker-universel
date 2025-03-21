#include <stdio.h>
#include <stdlib.h>
#include "interface.h"
#include "board.h"
#include "player.h"
#include "card.h"


// Display the entire board's info
void display_board(board gameboard) {
    int num_teams = get_number_of_teams(gameboard);
    printf("Current Board Status\n");
    printf("Number of teams: %d\n", num_teams);

    // Iterate over teams
    for (int team_id = 0; team_id < num_teams; team_id++) {
        printf("Team %d\n", team_id);
        printf("Score: %d\n", get_score_of_team(gameboard, team_id));

        // Iterate over players in each team
        int num_players = get_number_of_players_in_team(gameboard, team_id);
        for (int player_index = 0; player_index < num_players; player_index++) {
            player joueuse = get_player(gameboard, team_id, player_index);

            printf("\nPlayer ID: %d\n", get_player_id(joueuse));
            printf("Bet: %d\n", get_slate(joueuse));
            printf("Cards in Hand: %d\n", get_size_of_hand(joueuse));

            for (int card_index = 0; card_index < get_size_of_hand(joueuse); card_index++) {
                card carte = get_card_in_hand(joueuse, card_index);

                printf("Card id: %d, Value: %d\n", get_card_id(carte), get_value(carte));
            }
        }
    }

    // Display out-of-game cards
    int out_of_game_count = get_number_of_out_of_game_cards(gameboard);
    printf("Out Of Game Cards: %d\n", out_of_game_count);
    for (int i = 0; i < out_of_game_count; i++) {
        card oog_card = get_out_of_game_card(gameboard, i);
        printf("Card id: %d, Value: %d\n", get_card_id(oog_card), get_value(oog_card));
    }
}

