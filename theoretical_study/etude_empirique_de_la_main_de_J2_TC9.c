#include <stdio.h>
#include <stdlib.h>
#include "tache6.h"
#include "etude-empirique-de-la-main-de-J1.h"
#include "etude_empirique_de_la_main_de_J2_TC9.h"



// Simulate a random J2 hand WITHOUT any conditions
int* main_J2_incond() {
    int* j1_hand = main_J1();
    int* j2_hand = main_J2(j1_hand[0], j1_hand[1]);
    free(j1_hand);
    return j2_hand;
}

// Approximates Proba(J2 gets exactly (i,j)) over n random simulations
double P_approx_2_main(int i, int j, int n) {
    double proportion = 0;
    int* main;

    for (int d = 0; d < n; d++) {
        main = main_J2_incond();
        if (main[0] == i && main[1] == j) {
            proportion++;
        }
        free(main);
    }

    return proportion / n;
}

// Approximates the full distribution of hands for J2 over n random simulations
double* P_approx_2(int n) {
    double* proportion = calloc(6, sizeof(double));
    int* main;

    for (int d = 0; d < n; d++) {
        main = main_J2_incond();

        if (main[1] == 1) { // (1,1)
            proportion[0] += 1;
        }
        else if (main[0] == 1) {
            if (main[1] == 2) proportion[1] += 1; // (1,2)
            else proportion[2] += 1;              // (1,3)
        }
        else if (main[0] == 2) {
            if (main[1] == 2) proportion[3] += 1; // (2,2)
            else proportion[4] += 1;             // (2,3)
        }
        else { // (3,3)
            proportion[5] += 1;
        }

        free(main);
    }

    for (int i = 0; i < 6; i++) {
        proportion[i] /= n;
    }

    return proportion;
}
