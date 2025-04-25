#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../include/board.h"
#include "../../include/player.h"
#include "../../include/card.h"
#include "antimirroir.h"
#include "aggressive.h"

#define NB_RUNS 10
#define NB_ROUNDS 5

int main() {
    srand(time(NULL));
    FILE *fp = fopen("results_exp2.csv", "w");
    if (!fp) {
        perror("Failed to open results_exp2.csv");
        return 1;
    }

    fprintf(fp, "hand_size,run,antimirroir_win,time_ms,cards_played\n");

    for (int hand_size = 2; hand_size <= 10; hand_size += 2) {
        for (int run = 0; run < NB_RUNS; run++) {
            board gameboard = create_board();
            add_team(gameboard);
            add_team(gameboard);

            player p0 = create_player(); // antimirroir
            player p1 = create_player(); // aggressive

            add_player_to_team(gameboard, 0, p0);
            add_player_to_team(gameboard, 1, p1);

            for (int i = 0; i < hand_size; i++) {
                card c = create_card();
                set_value(c, (rand() % 2) + 1);
                add_card_to_hand(p0, c);
            }
            for (int i = 0; i < hand_size; i++) {
                card c = create_card();
                set_value(c, (rand() % 2) + 1);
                add_card_to_hand(p1, c);
            }

            int wins = 0, cards_played = 0;
            double time_taken = 0.0;

            for (int r = 0; r < NB_ROUNDS; r++) {
                set_slate(p0, antimirroir(gameboard, 0, p0, 1));
                set_slate(p1, aggressive(p1, 0));
                set_slate(p0, antimirroir(gameboard, 1, p0, 1));

                clock_t start = clock();
                int nb = antimirroir(gameboard, 2, p0, 1);
                int max_playable = get_size_of_hand(p0);
                if (nb > max_playable) nb = max_playable;

                for (int i = 0; i < nb; i++) {
                    int idx = antimirroir(gameboard, 3, p0, 1);
                    if (idx >= 0 && idx < get_size_of_hand(p0)) {
                        card c = get_card_in_hand(p0, idx);
                        remove_card_from_hand(p0, c);
                        play_card(p0, c);
                        cards_played++;
                    }
                }
                clock_t end = clock();
                time_taken += ((double)(end - start)) / CLOCKS_PER_SEC * 1000.0;

                int na = aggressive(p1, 1);
                int p1_hand = get_size_of_hand(p1);
                if (na > p1_hand) na = p1_hand;

                for (int i = 0; i < na; i++) {
                    int idx = aggressive(p1, 2);
                    if (idx >= 0 && idx < get_size_of_hand(p1)) {
                        card c = get_card_in_hand(p1, idx);
                        remove_card_from_hand(p1, c);
                        play_card(p1, c);
                    }
                }

                int score0 = 0, score1 = 0;
                int n0 = get_number_of_played_cards(p0);
                for (int i = 0; i < n0; i++) {
                    card c = get_played_card(p0, 0);
                    score0 += get_value(c);
                    remove_played_card(p0, c);
                }
                int n1 = get_number_of_played_cards(p1);
                for (int i = 0; i < n1; i++) {
                    card c = get_played_card(p1, 0);
                    score1 += get_value(c);
                    remove_played_card(p1, c);
                }

                if (score0 > score1) {
                    wins++;
                }
            }

            int win = (wins > NB_ROUNDS / 2) ? 1 : 0;
            fprintf(fp, "%d,%d,%d,%.2f,%d\n", hand_size, run, win, time_taken, cards_played);
            free_board(gameboard);
        }
    }

    fclose(fp);
    printf("[✔] Experiment 2 completed: results written to results_exp2.csv\n");
    return 0;
}
