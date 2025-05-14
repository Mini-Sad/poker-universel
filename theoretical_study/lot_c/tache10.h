/* Tâche C.10 - Etude empirique alternative de la main de J2 */

#ifndef __TACHE_C10__
#define __TACHE_C10__

/**
 * renvoie un flottant correspondant à la proportion de main (i2, j2) obtenue par J2 en n distribution
 */
double P_approx_2_alter_main(int i2, int j2, int n);

/**
 * renvoie une liste de flottant correspondant au proportion de chacune des mains obtenues par J2 en n distributions
 * correspondance entre les mains et leur indice dans la liste :
 * (1, 1) : 0
 * (1, 2) : 1
 * (1, 3) : 2
 * (2, 2) : 3
 * (2, 3) : 4
 * (3, 3) : 5
 */
double* P_approx_2_alter(int n);

#endif // __TACHE_C10__