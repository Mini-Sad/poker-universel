#include <stdio.h>
#include <stdlib.h>
#include "etude-empirique-alternative-de-la-main-de-J2.h" // Include the header where P_approx_2_alter() and P_approx_2_alter_main() are declared

int main() {
    int n = 100000; // Large number of simulations
    FILE *file1 = fopen("empirical_results_alter.csv", "w");

    if (file1 == NULL) {
        perror("Unable to open file empirical_results_alter.csv");
        return 1;
    }

    // Write header
    fprintf(file1, "C2_1,C2_2,Probability\n");

    // Generate proportions for all possible hands of J2 (altered version)
    double* proportions = P_approx_2_alter(n);
    int hands[6][2] = {{1, 1}, {1, 2}, {1, 3}, {2, 2}, {2, 3}, {3, 3}};
    for (int k = 0; k < 6; k++) {
        fprintf(file1, "%d,%d,%f\n", hands[k][0], hands[k][1], proportions[k]);
    }

    free(proportions);
    fclose(file1);
    printf("CSV file 'empirical_results_alter.csv' generated successfully.\n");

    // Second simulation: convergence of P((2,3)) using altered method
    FILE *file2 = fopen("empirical_results_main_alter.csv", "w");

    if (file2 == NULL) {
        perror("Unable to open file empirical_results_main_alter.csv");
        return 1;
    }

    // Write header
    fprintf(file2, "n,Probability\n");

    // Generate probability for each simulation count (1 to 100000)
    for (int k = 1; k <= 100000; k++) {
        double probability = P_approx_2_alter_main(2, 3, k);
        fprintf(file2, "%d,%f\n", k, probability);
    }

    fclose(file2);
    printf("CSV file 'empirical_results_main_alter.csv' generated successfully.\n");

    return 0;
}
