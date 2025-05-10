/* Tâche C.10 - Etude empirique alternative de la main de J2 */

#include <stdlib.h>
#include "tache3.h"
#include "tache6.h"
#include "tache10.h"

double P_approx_2_alter_main(int i2, int j2, int n) {
    double proportion = 0;

    for (int i1 = 1; i1 <= 3; i1++) {
        for (int j1 = i1; j1 <= 3; j1++) {
            double P1 = P_approx_1_main(i1, j1, n);
            double P2_1 = P_approx_2_1_main(i2, j2, i1, j1, n);
            proportion += P1 * P2_1;
        }
    }

    return proportion;
}


double* P_approx_2_alter(int n) {
    double* proportion = calloc(6, sizeof(double));
    double P_1;
    double* P_2_1;

    for (int i1 = 1; i1 <= 3; i1++) {
        for (int j1 = 1; j1 <= 3; j1++) {
            P_1 = P_approx_1_main(i1, j1, n);
            P_2_1 = P_approx_2_1(i1, j1, n);

            for (int i = 0; i < 6; i++) {
                proportion[i] += P_2_1[i]*P_1;
            }

            free(P_2_1);
        }
    }

    return proportion;
}



// #include <stdio.h>
// #include <time.h>

// void print_intlist(int* list, int size) {
// 	for (int i = 0; i < size; i++) {
// 		printf("[%d] -> ", list[i]);
// 	}
// 	printf("[]\n");
// }

// void print_floatlist(double* list, int size) {
// 	for (int i = 0; i < size; i++) {
// 		printf("[%f] -> ", list[i]);
// 	}
// 	printf("[]\n");
// }

// // tests des fonctions 
// int main() {
// 	srand(time(NULL));

// 	double proportion = P_approx_2_alter_main(1, 2, 1000000);
// 	printf("%f\n", proportion);

// 	double* proportions = P_approx_2_alter(1000000);
// 	print_floatlist(proportions, 6);
// 	return 0;
// }
