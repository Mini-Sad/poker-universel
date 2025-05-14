#include <stdio.h>
#include <stdlib.h>
#include "tache6.h" 

int main() {
    int i = 1, j = 2; // J1's hand
    int n = 100000;   // Large number of simulations for accuracy
    FILE *file1 = fopen("empirical_results.csv", "w");

    if (file1 == NULL) {
        perror("Unable to open file");
        return 1;
    }

    // Write header
    fprintf(file1, "C2_1,C2_2,Probability\n");

    // Generate probabilities for all possible hands of J2
    double* proportions = P_approx_2_1(i, j, n);
    int hands[6][2] = {{1, 1}, {1, 2}, {1, 3}, {2, 2}, {2, 3}, {3, 3}};
    for (int k = 0; k < 6; k++) {
        fprintf(file1, "%d,%d,%f\n", hands[k][0], hands[k][1], proportions[k]);
    }

    free(proportions);
    fclose(file1);
    printf("CSV file 'empirical_results.csv' generated successfully.\n");

    // Second simulation
    int i_prime = 2, j_prime = 3; // Specific hand for J2
    // int n_values[] = {100, 1000, 5000, 10000, 50000, 100000};
    // int size = sizeof(n_values) / sizeof(n_values[0]);
    FILE *file2 = fopen("empirical_results_main.csv", "w");

    if (file2 == NULL) {
        perror("Unable to open file");
        return 1;
    }

    // Write header
    fprintf(file2, "n,Probability\n");

    // Generate probabilities for each simulation count
    for (int k = 1; k <= 100000; k++) {
        // int n = n_values[k];
        double probability = P_approx_2_1_main(i_prime, j_prime, i, j, k);
        fprintf(file2, "%d,%f\n", k, probability);
    }

    fclose(file2);
    printf("CSV file 'empirical_results_main.csv' generated successfully.\n");

    return 0;
}
