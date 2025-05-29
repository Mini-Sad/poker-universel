#include "../include/card.h"
#include "../include/player.h"
#include "../include/board.h"
#include "../include/interface.h"

#include <stdlib.h>
#include <stdio.h>


void clear_input_buffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void clear_terminal() {
    printf("\x1B[H\x1B[J");
}

void wait_enter() {
    printf("Press [Enter] to continue\n");
    clear_input_buffer(); // to prevent current input to carry to the next input request
}

void print_cards(player joueuse) {
    int card_count = get_size_of_hand(joueuse);

    if (card_count < 1) {
        printf("Player %d: Cannot get any cards\n", get_player_id(joueuse));
    } else {
        printf("Player %d: Here are your cards:\n", get_player_id(joueuse));
        for (int card_index = 0; card_index < card_count; card_index++) {
            card tmp = get_card_in_hand(joueuse, card_index);
            printf("   [%d] Value : %d, Card ID : %d\n", card_index, get_value(tmp), get_card_id(tmp));
        }
    }

    printf("\n");
}


void display_board(board gameboard) {
    int nb_team = get_number_of_teams(gameboard);
    int nb_player = 0;
    player current_player = NULL;
    int bet = 0;
    int nb_cards = 0;
    card current_card = NULL;

    for (int team_index = 0; team_index < nb_team; team_index++) {
        nb_player = get_number_of_players_in_team(gameboard, team_index);
        printf("Team %d: score %d\n", team_index, get_score_of_team(gameboard, team_index));
        printf("%-10s%-10s%-10s%-50s\n", "Player", "Hand size", "Bet", "Played cards");
        printf("--------------------------------------------------------------------------------\n");
        
        for (int player_index = 0; player_index < nb_player; player_index++) {
            current_player = get_player(gameboard, team_index, player_index);
            bet = get_slate(current_player);
            printf("%-6s %-3d", "Player", get_player_id(current_player));

            printf("%9d ", get_size_of_hand(current_player));

            switch (bet) {
            case 1:
                printf("%-10s", "Win");
                break;
            case -1:
                printf("%-10s", "Loss");
                break;
            default:
                printf("%-10s", "None");
            }

            nb_cards = get_number_of_played_cards(current_player);
            if (nb_cards == 0) {
                printf("None");
            } else {
                for (int card_index = 0; card_index < nb_cards; card_index++) {
                    current_card = get_card_in_hand(current_player, card_index);
                    printf("ID: %2d Value: %1d", get_card_id(current_card), get_value(current_card));

                    if (card_index < nb_cards-1) printf(", ");
                }
            }

            printf("\n");
        }

        printf("--------------------------------------------------------------------------------\n\n");
    }

    wait_enter();
    clear_terminal();
}

int ask_gamble(player joueuse) {
    char buffer[16];
    int gamble;

    while (1) {
        // Showing the player's card
        print_cards(joueuse);
        printf("How much do you want to bet?\n   > ");

        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &gamble) == 1) { // try to parse the integer from the input
                clear_terminal();
                return gamble;
            } else {
                clear_terminal();
                printf("[SYSTEM]: Invalid input, not an integer!\n");
            }
        } else { // in case fgets fails, clear the input buffer and prompt again
            clear_input_buffer();
        }
    }
}

int ask_number_of_played_cards(player joueuse) {
    char buffer[16];
    int nb_cards;

    while (1) {
        // Showing the player's card
        print_cards(joueuse);
        printf("How many cards do you want to play?\n   > ");
        
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &nb_cards) == 1) { // try to parse the integer from the input
                clear_terminal();
                return nb_cards;
            } else {
                clear_terminal();
                printf("[SYSTEM]: Invalid input, not an integer!\n");
            }
        } else { // in case fgets fails, clear the input buffer and prompt again
            clear_input_buffer();
        }
    }
}

card ask_card(player joueuse) {
    char buffer[16];
    int card_index;

    while (1) {
        // Showing the player's card
        print_cards(joueuse);
        printf("Which card do you want to play?\n   > ");

        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &card_index) == 1) { // try to parse the integer from the input
                clear_terminal();
                return get_card_in_hand(joueuse, card_index);
            } else {
                clear_terminal();
                printf("[SYSTEM]: Invalid input, not an integer!\n");
            }
        } else { // in case fgets fails, clear the input buffer and prompt again
            clear_input_buffer();
        }
    }
}

void display_end_game(board gameboard) {
    int nb_teams = get_number_of_teams(gameboard);
    int best_score = -1;
    int best_team = -1;
    int score;

    printf("That's a wrap! Three rounds, countless decisions.\n");
    printf("Let's have a look at the results!\n\n");
    printf("Score:\n");

    // Finding the result of the game
    for (int team_index = 0; team_index < nb_teams; team_index++) {
        score = get_score_of_team(gameboard, team_index);
        printf("Team %d: %d\n", team_index, score);

        if (best_score < score) {
            best_score = score;
            best_team = team_index;
        } else if (best_score == score) {
            best_team = -1;
        }
    }

    if (best_team == -1) {
        printf("\nIt's a tie! Both teams finished with %d points.\n", best_score);
    } else {
        printf("\nAfter an intense game, Team %d comes out on top with %d points! Congratulations!\n", best_team, best_score);
    }
}

void display_message(char* str) {
    printf("[NOTICE]: %-60s\n", str);
}
