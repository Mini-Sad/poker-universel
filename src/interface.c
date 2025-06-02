#include <stdio.h>
#include "../include/interface.h"
#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"

// Display the entire board's info
void display_board(board gameboard) {
    int num_teams = get_number_of_teams(gameboard);

    printf("\n======================================\n");
    printf("       🃏 Current Board Status 🃏\n");
    printf("======================================\n");
    printf("Number of Teams: %d\n", num_teams);

    // Iterate over teams
    for (int team_id = 0; team_id < num_teams; team_id++) {
        printf("\n🔷 Team %d\n", team_id);
        printf("   Score: %d\n", get_score_of_team(gameboard, team_id));

        // Iterate over players in each team
        int num_players = get_number_of_players_in_team(gameboard, team_id);

        for (int player_index = 0; player_index < num_players; player_index++) {
            player joueuse = get_player(gameboard, team_id, player_index);

            printf("\n   👤 Player ID: %d\n", get_player_id(joueuse));
            printf("   💰 Bet: %d\n", get_slate(joueuse));
            printf("   🃏 Cards in Hand (%d):\n", get_size_of_hand(joueuse));

            for (int card_index = 0; card_index < get_size_of_hand(joueuse); card_index++) {
                card carte = get_card_in_hand(joueuse, card_index);

                printf("      ➤ Card ID: %d, Value: %d\n", get_card_id(carte), get_value(carte));
            }
        }
    }

    // Display out-of-game cards
    int out_of_game_count = get_number_of_out_of_game_cards(gameboard);

    printf("\n📦 Out Of Game Cards (%d):\n", out_of_game_count);
    for (int i = 0; i < out_of_game_count; i++) {
        card oog_card = get_out_of_game_card(gameboard, i);
        printf("   ➤ Card ID: %d, Value: %d\n", get_card_id(oog_card), get_value(oog_card));
    }
    printf("======================================\n\n");
}

// Ask a player how much to gamble (1 for Victoire, -1 for Défaite)
int ask_gamble(player joueuse) {
    int gamble_amount;

    printf("\n💸 Player %d, what is your gamble?\n ", get_player_id(joueuse));

    scanf("%d", &gamble_amount);
    return gamble_amount;
}

/**
 * Ne marche pas comme voulu
 */
// Ask a player how many cards they want to play (1 or 2 cards allowed)
int ask_number_of_played_cards(player joueuse) {
    int num_cards;
    int hand_size = get_size_of_hand(joueuse);

    // Display the cards the player chose to play

    if (hand_size == 1){
        printf("\n🃏 Player %d, You can only play one card \n ", get_player_id(joueuse));
        num_cards = 1;
        return num_cards;
    }

    /**
     * this doesn't show all the cards
     * player doesn't know what are their cards before choosing how many to play
     */
    printf("\n🃏 Player %d, These are your cards:\n", get_player_id(joueuse));
    for (int i = 0; i < hand_size; i++) {
        card chosen_card = get_card_in_hand(joueuse, i);
        printf("   ➤ Card ID: %d, Value: %d\n", get_card_id(chosen_card), get_value(chosen_card));
    }

    printf("\n🃏 You have %d cards. How many do you want to play? \n", hand_size);
    scanf("%d", &num_cards);

    return num_cards;
}

// Ask a player which card they want to play
card ask_card(player joueuse) {
    int card_index;
    int hand_size = get_size_of_hand(joueuse);

    printf("\n🎴 Player %d, These are your cards:\n", get_player_id(joueuse));
    for (int i = 0; i < hand_size; i++) {
        card c = get_card_in_hand(joueuse, i);
        printf("   [%d] Card ID: %d, Value: %d\n", i, get_card_id(c), get_value(c));
    }
    if (hand_size == 1){
        printf("\n🃏 Player %d, You can only play one card \n ", get_player_id(joueuse));
        card_index = 0;
    } else {
        while (scanf("%d", &card_index) != 1 || card_index < 0 || card_index >= hand_size) {
            printf("Invalid choice. Choose a card index between 0 and %d: ", hand_size - 1);
            while (getchar() != '\n');  // Clear input buffer
        }
    }

    card chosen_card = get_card_in_hand(joueuse, card_index);

    // Display the chosen card
    printf("\n🎴 You chose to play: Card ID: %d, Value: %d\n", get_card_id(chosen_card), get_value(chosen_card));

    return chosen_card;
}

// Display the endgame message along with the final board
void display_end_game(board gameboard) {
    printf("\n======================================\n");
    printf("          🎊 Game Over! 🎊\n");
    printf("======================================\n");
    display_board(gameboard);
}

// Display a given message
void display_message(char* msg) {
    printf("\n📢 %s\n", msg);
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
