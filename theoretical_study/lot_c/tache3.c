/* Tâche C.3 - Etude empirique de la main de J1 */

#include <stdlib.h>
#include "tache3.h"

/**
 * Implémentation :
 * On choisit un nombre i1 entre 1 et 6 puis i2' entre 1 et 5
 * (entre 0 et 5 puis entre 0 et 4 pour des indices)
 * si i1 <= i2 on considère l'indice i2 = i2' + 1, sinon on garde i2', càd i2 = i2'
 */
int* distrib(int* pioche, int taille) {	
	int* valeurs = malloc(2 * sizeof(int));
	int i1, i2;

	i1 = rand() % taille;
	valeurs[0] = pioche[i1];
	
	i2 = rand() % (taille-1);
	if (i1 == i2) i2++;
	valeurs[1] = pioche[i2];

	return valeurs;
}

int* main_J1() {
	int pioche[6] = {1, 1, 2, 2, 3, 3};
	int* main = distrib(pioche, 6);

	if (main[0] > main[1]) {
		int tmp = main[0];
		main[0] = main[1];
		main[1] = tmp;
	}

	return main;
}



double P_approx_1_main(int i, int j, int n) {
	double proportion = 0;
	int* main;

	for (int d = 0; d < n; d++) {
		main = main_J1();

		if ((main[0] == i) && (main[1] == j)) {
			proportion++;
		}

		free(main);
	}

	proportion /= n; // normalisation
	return proportion;
}



double* P_approx_1(int n) {
	double* proportion = calloc(6, sizeof(double));
	int* main;

	for (int d = 0; d < n; d++) {
		main = main_J1();

		if (main[1] == 1) { // cas (1, 1)
			proportion[0] += 1;
		}
		
		else if (main[0] == 1) { // cas (1, X)
			if (main[1] == 2) { // cas (1, 2)
				proportion[1] += 1;
			}
			
			else { // main[1] == 3, cas (1, 3)
				proportion[2] += 1;
			}
		}
		
		else if (main[0] == 2) { // cas (2, X)
			if (main[1] == 2) { // cas (2, 2)
				proportion[3] += 1;
			}

			else { // main[1] == 3, cas (2, 3)
				proportion[4] += 1;
			}
		}
		
		else { // main[0] == 3, cas (3, 3)
			proportion[5] += 1;
		} 

		free(main);
	}

	for (int i = 0; i < 6; i++) {
		proportion[i] /= n; // normalisation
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

// 	for (int i = 0; i < 100; i++) {
// 		int* main1 = main_J1();
// 		print_intlist(main1, 2);
// 	}

// 	double proportion = P_approx_1_main(1, 2, 1000000);
// 	printf("%f\n", proportion);

// 	double* proportions = P_approx_1(1000000);
// 	print_floatlist(proportions, 6);
// 	return 0;
// }
