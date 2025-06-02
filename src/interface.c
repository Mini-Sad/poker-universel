#include "../include/card.h"
#include "../include/player.h"
#include "../include/board.h"
#include "../include/interface.h"

#include <stdlib.h>
#include <stdio.h>


// Clears the input stream
void clear_input_buffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Clears the terminal window screen
void clear_terminal() {
    printf("\x1B[H\x1B[J"); // ANSI control sequences
}

// Wait for the user to press enter
void wait_enter() {
    printf("Press [Enter] to continue\n");
    clear_input_buffer(); // to prevent current input to carry to the next input request
}

/**
 * \brief Print the cards a player played
 * \param joueuse the player who has the cards
 */
 void print_cards(player joueuse) {
    int card_count = get_size_of_hand(joueuse);

    if (card_count < 1) {
        printf("Player %d: Cannot get any cards\n", get_player_id(joueuse));
    } else {
        // Print cards in a list format
        printf("Player %d: Here are your cards:\n", get_player_id(joueuse));
        for (int card_index = 0; card_index < card_count; card_index++) {
            card tmp = get_card_in_hand(joueuse, card_index);
            printf("    [%d] Value : %d, Card ID: %d\n", card_index, get_value(tmp), get_card_id(tmp));
        }
    }

    printf("\n");
}

/**
 * \brief Print the amount of tokens of a player
 * \param joueuse the player who has the tokens
 */
void print_tokens(player joueuse) {
    printf("Player %d: You have %d tokens.\n\n", get_player_id(joueuse), get_tokens(joueuse));
}

/**
 * \brief Ask the player for an integer input
 * \param joueuse the player to ask
 * \param msg the message to display
 */
int ask_player(player joueuse, char *msg) {
    char buffer[100];
    int input;
    char extra;

    while (1) {
        printf("\n");
        print_cards(joueuse);
        print_tokens(joueuse);
        printf("%s\n    > ", msg);
        
        if (!fgets(buffer, sizeof(buffer), stdin)) { // in case fgets fails, clear the input buffer and prompt again
            clear_input_buffer();
            clear_terminal();
            printf("[SYSTEM]: Error or EOF detetected.\n");
            continue;

        }

        if (sscanf(buffer, "%d %c", &input, &extra) == 1) { // try to parse the integer from the input
            clear_terminal();
            return input;
        } else {
            clear_terminal();
            printf("[SYSTEM]: Invalid input, not an integer!\n");
        }
    }
}


void display_board(board gameboard) {
    int nb_team = get_number_of_teams(gameboard);
    int nb_player = 0;
    player current_player = NULL;
    int bet = 0;
    int nb_cards = 0;
    card current_card = NULL;

    // Shows the teams in a table with the player, the number of cards left, their bet and the cards they played
    for (int team_index = 0; team_index < nb_team; team_index++) {
        nb_player = get_number_of_players_in_team(gameboard, team_index);

        // Header of the table
        printf("Team %d: score %d\n", team_index, get_score_of_team(gameboard, team_index));
        printf("%-10s%-11s%-11s%-9s%-39s\n", "Player", "Hand size", "Tokens", "Bet", "Played cards");
        printf("--------------------------------------------------------------------------------\n");
        
        // Content of the table
        for (int player_index = 0; player_index < nb_player; player_index++) {
            current_player = get_player(gameboard, team_index, player_index);
            bet = get_slate(current_player);
            nb_cards = get_number_of_played_cards(current_player);

            // Player section
            printf("%-7s%-3d", "Player", get_player_id(current_player));

            // Hand size section
            printf("%-2d%-9s", get_size_of_hand(current_player), "Cards");

            // Tokens section
            printf("%-3d%-8s", get_tokens(current_player), "Tokens");

            // Bet section
            if (bet > 0) {
                printf("%-5s%-4d", "Win", bet);
            } else if (bet < 0) {
                printf("%-5s%-4d", "Loss", -bet);
            } else {
                printf("%-9s", "None");
            }

            // Played cards section
            if (nb_cards == 0) {
                printf("%-39s", "None");
            } else {
                // Print cards played in a column
                for (int card_index = 0; card_index < nb_cards; card_index++) {
                    current_card = get_played_card(current_player, card_index);
                    // ID can be replaced by color
                    printf("%d. (Value: %1d, ID: %2d)", card_index+1, get_value(current_card), get_card_id(current_card));

                    // Goes to the next line at the same column
                    if (card_index < nb_cards-1) printf("\x1B[E\x1B[41C");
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
    return ask_player(joueuse, "How much do you want to bet?");
}

int ask_number_of_played_cards(player joueuse) {
    return ask_player(joueuse, "How many cards do you want to play?");
}

card ask_card(player joueuse) {
    return get_card_in_hand(joueuse, ask_player(joueuse, "Which card do you want to play?"));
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
    printf("[NOTICE]: %-70s\n", str);
}

bet_color ask_bet_color(void) {
    int choix;
    printf("\n🎨 Sur quelle couleur voulez-vous parier ?\n");
    printf("   [0] Rouge\n");
    printf("   [1] Noir\n");
    printf("   [2] Multicolore\n");
    printf("Votre choix : ");
    while (scanf("%d", &choix) != 1 || choix < 0 || choix > 2) {
        printf("Choix invalide. Entrez 0 (Rouge), 1 (Noir) ou 2 (Multicolore) : ");
        while (getchar() != '\n');
    }
    return (bet_color)choix;
}
