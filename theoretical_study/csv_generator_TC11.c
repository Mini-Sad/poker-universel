#include <stdio.h>
#include <stdlib.h>
#include "etude-empirique-alternative-de-la-main-de-J2.h" // fo P_approx_2_alter() et P_approx_2_alter_main()
#include "etude_empirique_de_la_main_de_J2_TC9.h"          // for P_approx_2() et P_approx_2_main()

int main() {
    int n = 100000;
    int hands[6][2] = {{1, 1}, {1, 2}, {1, 3}, {2, 2}, {2, 3}, {3, 3}};

    // ----- ALTERED HISTOGRAM -----
    FILE *file1 = fopen("empirical_results_alter_TC11.csv", "w");
    if (!file1) { perror("Unable to open file empirical_results_alter_TC11.csv"); return 1; }
    fprintf(file1, "C2_1,C2_2,Probability\n");
    double* proportions_alter = P_approx_2_alter(n);
    for (int k = 0; k < 6; k++) {
        fprintf(file1, "%d,%d,%f\n", hands[k][0], hands[k][1], proportions_alter[k]);
    }
    free(proportions_alter);
    fclose(file1);
    printf("CSV 'empirical_results_alter_TC11.csv' generated.\n");

    // ----- STANDARD HISTOGRAM -----
    FILE *file3 = fopen("empirical_results_std_TC11.csv", "w");
    if (!file3) { perror("Unable to open file empirical_results_std_TC11.csv"); return 1; }
    fprintf(file3, "C2_1,C2_2,Probability\n");
    double* proportions_std = P_approx_2(n);
    for (int k = 0; k < 6; k++) {
        fprintf(file3, "%d,%d,%f\n", hands[k][0], hands[k][1], proportions_std[k]);
    }
    free(proportions_std);
    fclose(file3);
    printf("CSV 'empirical_results_std_TC11.csv' generated.\n");

    // ----- ALTERED CONVERGENCE -----
    FILE *file2 = fopen("empirical_results_main_alter_TC11.csv", "w");
    if (!file2) { perror("Unable to open file empirical_results_main_alter_TC11.csv"); return 1; }
    fprintf(file2, "n,Probability\n");
    for (int k = 1; k <= 100000; k++) {
        double probability = P_approx_2_alter_main(2, 3, k);
        fprintf(file2, "%d,%f\n", k, probability);
    }
    fclose(file2);
    printf("CSV 'empirical_results_main_alter_TC11.csv' generated.\n");

    // ----- STANDARD CONVERGENCE -----
    FILE *file4 = fopen("empirical_results_main_TC11.csv", "w");
    if (!file4) { perror("Unable to open file empirical_results_main_TC11.csv"); return 1; }
    fprintf(file4, "n,Probability\n");
    for (int k = 1; k <= 100000; k++) {
        double probability = P_approx_2_main(2, 3, k);
        fprintf(file4, "%d,%f\n", k, probability);
    }
    fclose(file4);
    printf("CSV 'empirical_results_main_TC11.csv' generated.\n");

    return 0;
}