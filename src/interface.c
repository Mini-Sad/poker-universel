#include <stdio.h>
#include "../include/interface.h"
#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"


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


// Ask a player how much to gamble
int ask_gamble(player joueuse) {
    int gamble_amount;

    printf("Player %d, how much do you want to gamble? ", get_player_id(joueuse));
    scanf("%d", &gamble_amount); // not safe
    // 0 is the default value, it should not be allowed
    // aswell as non integer amount 

    return gamble_amount;
}


// Ask a player how many cards they want to play
int ask_number_of_played_cards(player joueuse) {
    int num_cards;

    printf("Player %d, how many cards do you want to play? ", get_player_id(joueuse));
    // Should show how many cards left the player has 
    scanf("%d", &num_cards); // not safe

    return num_cards;
}


// Ask a player which card they want to play
card ask_card(player joueuse) {
    int card_index;

    printf("Player %d, choose a card to play\n", get_player_id(joueuse));
    // Should show the cards of the player
    scanf("%d", &card_index); // not safe

    return get_card_in_hand(joueuse, card_index);
}


// Display the endgame message along with the final board
void display_end_game(board gameboard) {
    printf("Game Over! Final Results: \n");
    display_board(gameboard);
}


// Display a given meassage
void display_message(char* msg){
    printf("%s\n", msg);
}