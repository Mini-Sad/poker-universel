#ifndef __BOARD__H__
#define __BOARD__H__
#include "player.h"
#include "card.h"


typedef struct board_t* board;


//@brief creates an empty board
//@param nothing
//@return an empty board
board create_board();


//@brief frees the allocated memory to the board 
//@param board
//@return nothing 
void free_board(board plateau);


//@brief adds a team in the board
//@param board
//@return nothing
void add_team(board plateau);


//@brief  calculates the number of teams in the board
//@param board 
//@return the number of teams in the board
int get_number_of_teams(board plateau);




//@brief assigns the player to the team with the ID team_id 
//@param board,int,player
//@return nothing
void add_player_to_team(board plateau,int team_id,player joueuse);


//@brief looks for the team with the ID id_team  and then looks for the players in the team
//@param board,int 
//@return the number of players of the team with the ID  id_team
int get_number_of_players_in_team(board plateau,int team_id);




//@brief looks for the team with the ID id_team  and then looks for the players in the team and then the index
//@param board,int 
//@return the player from a team with the ID  team_id and index  player_index.
player get_player(board plateau,int team_id,int player_index);




//@brief looks for the team with the ID team_id then looks for the score
//@param board,int
//@return the score of the team with the ID team_id
int get_score_of_team(board plateau,int team_id);




//@brief changes the score of the team with the ID team_id with deux
//@param board,int
//@return nothing
void set_score_of_team(board plateau,int team_id,int n);




//@brief adds the card to the set of set-aside cards
//@param board,card
//@return nothing
void add_out_of_game_card(board plateau,card carte);




//@brief looks for each set-aside card in the board and adds the number in  a counter
//@param board,int
//@return the number of set-aside cards
int  get_number_of_out_of_game_cards(board plateau);


//@brief looks for each set-aside card in the board and finds the card with index card_index
//@param  board,int
//@return the set-asides card with index card_index
card get_out_of_game_card(board plateau,int card_index);




//@brief removes card carte from  set-asides cards
//@param board,int
//@return nothing
void remove_out_of_game_card(board plateau,card carte);

/** 
 * \brief E.4 Apply the effect of a special card
 * \param b The game board
 * \param special The special card to apply
 * \param user The player who is applying the special effect
 */

void apply_special_effect(board b, card special, player user);



#endif


