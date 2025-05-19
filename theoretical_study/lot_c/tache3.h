/* Tâche C.3 - Etude empirique de la main de J1 */

#ifndef __TACHE_C3__
#define __TACHE_C3__

/**
 * simule une distribution de 2 cartes de la pioche
 */
int* distrib(int* pioche, int taille);


/**
 * renvoie une simulation de la main de J1
 */
int* main_J1(void);


/**
 * renvoie un floattant correspondant à la proportion de la main (i, j) obtenue par J1 en n distributions
 */
double P_approx_1_main(int i, int j, int n);


/**
 * renvoie une liste de flottant correspondant au proportion de chacune des mains obtenues par J1 en n distributions
 * correspondance entre les mains et leur indice dans la liste :
 * (1, 1) : 0
 * (1, 2) : 1
 * (1, 3) : 2
 * (2, 2) : 3
 * (2, 3) : 4
 * (3, 3) : 5
 */
double* P_approx_1(int n);

#endif // __TACHE_C3__