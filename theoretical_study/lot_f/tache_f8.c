/* Tâche F.8 - Etude empirique des stratégies mixtes */
/* Auteur : Ronan Vergel */

#include <stdlib.h>
#include <time.h>

#include "../lot_c/tache6.h"

/**
 * Implémenter deux fonctions E_G1_J1_mixte(i,j,p_1,q_1)
 * et E_G1_J2_mixte(i,j,p_1,q_1) retournant l'espérance
 * empirique des gains des deux joueuses après la première
 * manche.
 */
double E_G1_J1_mixte(int i, int j, double p_1, double q_1) {
    int n = 100000;     // nombre de simulation
    double E = 0;
    int J1[2] = {i, j}; // main de J1
    int* J2;            // main de J2
    double r; // random number
    int pari_J1, pari_J2;

    for (int k = 0; k < n; k++) {
        J2 = main_J2(i, j);

        r = (double)rand()/RAND_MAX;

        // un pari égal à 1 correspond à parier victoire et 0 correspond à défaite
        pari_J1 = r < p_1 ? 1 : 0;
        pari_J2 = r < q_1 ? 1 : 0;

        if (pari_J1 == 1 && J1[pari_J1] > J2[pari_J2]) E++;
        if (pari_J1 == 0 && J1[pari_J1] < J2[pari_J2]) E++;
        
        free(J2);
    }

    return E/n;
}

double E_G1_J2_mixte(int i, int j, double p_1, double q_1) {
    int n = 100000; // nombre de simulation
    double E = 0;
    int J1[2] = {i, j}; // main de J1
    int* J2;            // main de J2
    double r; // random number
    int pari_J1, pari_J2;

    for (int k = 0; k < n; k++) {
        J2 = main_J2(i, j);

        r = (double)rand()/RAND_MAX;

        // un pari = 1 correspond à parier victoire et pari = 0 correspond à défaite
        pari_J1 = r < p_1 ? 1 : 0;
        pari_J2 = r < q_1 ? 1 : 0;

        if (pari_J2 == 1 && J1[pari_J1] < J2[pari_J2]) E++;
        if (pari_J2 == 0 && J1[pari_J1] > J2[pari_J2]) E++;
        
        free(J2);
    }

    return E/n;
}

/**
 * Implémenter une fonction best_response_J1(i,j,q_1)
 * retournant la meilleur réponse de J1 étant donnée la
 * stratégie de J2, en maximisant la fonction
 * E_G1_J1_mixte(i,j,p_1,q_1) par rapport à p_1.
 */
double best_reponse_J1(int i, int j, double q_1) {
    int n = 1000; // précision de l'estimation p_1
    double p_best = 0;
    double E_best = 0;
    double p;
    double E;

    for (int k = 0; k <= n; k++) {
        p = (double) k/n;
        E = E_G1_J1_mixte(i, j, p, q_1);

        if (E > E_best) {
            E_best = E;
            p_best = p;
        }
    }

    return p_best;
}

/**
 * Implémenter une fonction best_response_J2(i,j,p_1)
 * retournant la meilleur réponse de J2 étant donnée la
 * stratégie de J1, en maximisant la fonction
 * E_G1_J2_mixte(i,j,p_1,q_1) par rapport à q_1.
 */
double best_reponse_J2(int i, int j, double p_1) {
    int n = 1000; // précision de l'estimation de q_1
    double q_best = 0;
    double E_best = 0;
    double E;

    for (int q = 0; q <= n; q++) {
        E = E_G1_J2_mixte(i, j, p_1, q);

        if (E > E_best) {
            E_best = E;
            q_best = (double) q;
        }
    }

    q_best /= n;
    return q_best;
}

/**
 * Implémenter une fonction Nash(i,j) retournant un équilibre
 * de Nash, de cette façon:
 * On part d'une stratégie p_1(0), q_1(0) arbitraire, puis
 * l'on définit p_1(1) comme la meilleure réponse à q_1(0),
 * puis q_1(1) comme la meilleure réponse à p_1(1), et ainsi
 * de suite : si p_1(k) et q_1(k) sont définis, on définit alors
 * p_1(k+1) comme la meilleure réponse à q_1(k), puis q_1(k_1)
 * comme la meilleure réponse à p_1(k+1).
 */
double* Nash(int i, int j) {
    int n = 1; // nombre d'ajustement des stratégies
    
    // stratégies initiales arbitraires
    double* stratégie = malloc(2*sizeof(int)); // index 0: p_1, index 1: q_1
    stratégie[0] = 0.3;
    stratégie[1] = 0.7;

    for (int k = 0; k < n; k++) {
        stratégie[0] = best_reponse_J1(i, j, stratégie[1]);
        stratégie[1] = best_reponse_J2(i, j, stratégie[0]);
    }

    return stratégie;
}

#include <stdio.h>

int main() {
    srand(time(NULL));

    double esperence;
    double strat_opti;
    double* equilibre_nash;
    
    esperence = E_G1_J1_mixte(2, 3, 1, 0);
    printf("esperence gain de J1 = %f\n", esperence);

    esperence = E_G1_J2_mixte(2, 3, 1, 0);
    printf("esperence gain de J2 = %f\n", esperence);


    strat_opti = best_reponse_J1(2, 3, 0);
    printf("stratégie optimale de J1 si q_1 = 0 : %f\n", strat_opti);
    
    strat_opti = best_reponse_J2(2, 3, 1);
    printf("stratégie optimale de J2 si p_1 = 1 : %f\n", strat_opti);
    

    equilibre_nash = Nash(2, 3);
    printf("équilibre de Nash avec main de J1 = (2, 3) : p_1 = %f, q_1 = %f\n", equilibre_nash[0], equilibre_nash[1]);
    return 0;
}


/**
 * Après avoir testé la fonction Nash(int, int) en modifiant les stratégies initiales des joueuses,
 * l'équilibre de Nash semble toujours être atteint en une boucle for, ce qui est cohérent avec ce
 * qui a été trouvé à la tâche F.6 car les stratégies optimales des joueuses ne dépendent pas de la
 * stratégie de la joueuse adverse.
 */