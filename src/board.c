#include <stdlib.h>
#include <stdio.h>
#include "../include/board.h"
#include "../include/card.h"
#include "../include/player.h"


// Maximum number of teams and players and out-of-game cards
// #define MAX_TEAMS 2
// #define MAX_PLAYERS_PER_TEAM 2
// #define MAX_OUT_OF_GAME_CARDS 20 
/*
These param will be declared in the main
*/

// Internal structure for team 
struct team_t {
    player* players;  // Array of players
    int player_count;                      // Number of players in the team
    int score;                             // Team's score
};

// Internal structure for board 
struct board_t {
    struct team_t* teams;    // Array of teams
    card* out_of_game_cards; // Set-aside cards
    int out_of_game_count;             // Number of set-aside cards
    int team_count;                    // Number of teams
};




// Create an empty board
board create_board() {
    struct board_t* new_board = malloc(sizeof(struct board_t));
    if (!new_board) {
        perror("Failed to allocate memory for board");
        exit(EXIT_FAILURE);
    }

    new_board->teams = NULL;
    new_board->out_of_game_cards = NULL;
    new_board->team_count = 0;  // Initialize with no teams
    new_board->out_of_game_count = 0; // Initialize with no set-aside cards

    return (board)new_board;    // Return as abstract type to match the header definition of board as void*
}

// Free the allocated memory for the board and its players
void free_board(board plateau) {
    struct board_t* brd = plateau;

    // Free all players in each team
    for (int i = 0; i < brd->team_count; i++) {
        free(brd->teams[i].players); // Free players array
    }
    free(brd->teams); // Free teams array
    free(brd->out_of_game_cards); // Free out-of-game cards
    free(brd);
}


void add_team(board plateau) {
    struct board_t* brd = (struct board_t*)plateau;

    // Expand the teams array by 1
    brd->teams = realloc(brd->teams, sizeof(struct team_t) * (brd->team_count + 1));
    if (!brd->teams) {
        perror("Failed to allocate memory for a new team");
        exit(EXIT_FAILURE);
    }

    // Initialize the new team
    struct team_t* new_team = &brd->teams[brd->team_count];
    new_team->players = NULL;       // No players initially
    new_team->player_count = 0;     // Initialize player count
    new_team->score = 0;            // Initialize score

    brd->team_count++;
}


// Get the current number of teams on the board
int get_number_of_teams(board plateau) {
    struct board_t* brd = (struct board_t*)plateau;
    return brd->team_count;
}

// Add a player to a specific team by ID
void add_player_to_team(board plateau, int team_id, player joueuse) {
    struct board_t* brd = plateau;

    // Validate team ID
    if (team_id < 0 || team_id >= brd->team_count) {
        return;
    }

    struct team_t* team = &brd->teams[team_id];

    // Expand the players array by 1
    team->players = realloc(team->players, sizeof(player) * (team->player_count + 1));
    if (!team->players) {
        perror("Failed to allocate memory for a new player");
        exit(EXIT_FAILURE);
    }

    team->players[team->player_count] = joueuse; 
    team->player_count++; 
}

// Get the number of players in a specific team
int get_number_of_players_in_team(board plateau, int team_id) {
    struct board_t* brd = plateau;

    // Validate team ID
    if (team_id < 0 || team_id >= brd->team_count) {
        return 0;
    }

    return brd->teams[team_id].player_count;
}

// to get a player from a team by team ID and player index
player get_player(board plateau, int team_id, int player_index) {
    struct board_t* brd = plateau;

    // Validate team ID
    if (team_id < 0 || team_id >= brd->team_count) {
        return NULL;
    }

    struct team_t* team = &brd->teams[team_id];

    // Validate player index
    if (player_index < 0 || player_index >= team->player_count) {
        return NULL;
    }

    return team->players[player_index];
}

// Get the score of a specific team
int get_score_of_team(board plateau, int team_id) {
    struct board_t* brd = plateau;

    // Validate team ID
    if (team_id < 0 || team_id >= brd->team_count) {
        return 0;
    }

    return brd->teams[team_id].score;
}

// Update the score of a specific team
void set_score_of_team(board plateau, int team_id, int n) {
    struct board_t* brd = plateau;

    // Validate team ID
    if (team_id < 0 || team_id >= brd->team_count) {
        return;
    }

    brd->teams[team_id].score = n;
}

// Add a card to the out-of-game set
void add_out_of_game_card(board plateau, card carte) {
    struct board_t* brd = plateau;

    // Expand the out-of-game cards array by 1
    brd->out_of_game_cards = realloc(brd->out_of_game_cards, sizeof(card) * (brd->out_of_game_count + 1));
    if (!brd->out_of_game_cards) {
        perror("Failed to allocate memory for out-of-game cards");
        exit(EXIT_FAILURE);
    }

    brd->out_of_game_cards[brd->out_of_game_count] = carte;
    brd->out_of_game_count++;
}

// Get the number of set-aside (out-of-game) cards
int get_number_of_out_of_game_cards(board plateau) {
    return (plateau)->out_of_game_count;
}

// Get an out-of-game card by index
card get_out_of_game_card(board plateau, int card_index) {
    struct board_t* brd = plateau;

    // Validate card index
    if (card_index < 0 || card_index >= brd->out_of_game_count) {
        return NULL;
    }

    return brd->out_of_game_cards[card_index];
}

// Remove a card from the out-of-game set
void remove_out_of_game_card(board plateau, card carte) {
    struct board_t* brd = plateau;

    for (int i = 0; i < brd->out_of_game_count; i++) {
        if (brd->out_of_game_cards[i] == carte) {

            // Shift remaining cards to fill the gap
            for (int j = i; j < brd->out_of_game_count - 1; j++) {
                brd->out_of_game_cards[j] = brd->out_of_game_cards[j + 1];
            }

            brd->out_of_game_count--;
            // Resize the array to free unused memory
            brd->out_of_game_cards = realloc(brd->out_of_game_cards, sizeof(card) * brd->out_of_game_count);
            return;
        }
    }
}

// E.4
void apply_special_effect(board b, card special, player user) {
    if (!is_special(special)) return;

    switch (get_special_effect(special)) {
        case LAURENCE_BOURARD:
            invert_all_bets(b);
            break;
        case MATHILDE_MOUGEOT:
            double_all_bet_rewards(b);
            break;
        // will Implement a few more sooner
        default:
            break;
    }
}
