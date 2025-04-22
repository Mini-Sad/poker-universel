#include <stdlib.h>
#include "etude-empirique-de-la-main-de-J1.h"

void swap(int* a, int* b) {
	int tmp = *a;
	*a = *b;
	*b = tmp;
}



/**
 * On choisit un nombre i1 entre 1 et 6 puis i2' entre 1 et 5
 * (entre 0 et 5 puis entre 0 et 4 pour des indices)
 * si i1 <= i2 on considère l'indice i2 = i2' + 1, sinon on garde i2', càd i2 = i2'
 */
int* distrib(int* pioche) {
	int i1, i2;
	int* valeurs = malloc(2 * sizeof(int));

	i1 = rand() % 6;
	i2 = rand() % 5;

	// si i2 < i1 on ne fait rien
	if (i1 <= i2) {
		i2++;
		// pour garder l'ordre i2 < i1
		swap(&i1, &i2);
	}

	valeurs[0] = pioche[i2];
	valeurs[1] = pioche[i1];
	return valeurs;
}

int* main_J1() {
	int pioche[6] = {1, 1, 2, 2, 3, 3};
	return distrib(pioche);
}



double P_approx_1_main(int i, int j, int n) {
	double proportion = 0;
	int* main;

	for (int d = 0; d < n; d++) {
		main = main_J1();

		if ((main[0] == i) && (main[1] == j)) {
			proportion++;
		}
	}

	proportion /= n; // normalisation
	return proportion;
}



double* P_approx_1(int n) {
	double* proportion = malloc(6 * sizeof(double));
	int* main;

	for (int d = 0; d < n; d++) {
		main = main_J1();

		if (main[1] == 1) proportion[0] += 1; // cas (1, 1)
		else if (main[0] == 3) proportion[5] += 1; // cas (3, 3)
		else if (main[0] == 1) {
			if (main[1] == 2) proportion[1] += 1; // cas (1, 2)
			else proportion[2] += 1; // cas (1, 3)
		}
		else { // main[0] == 2, cas (2, X)
			if (main[1] == 2) proportion[3] += 1; // cas (2, 2)
			else proportion[4] += 1; // cas (2, 3)
		}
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

// 	int* main1 = main_J1();
// 	print_intlist(main1, 2);

// 	double proportion = P_approx_1_main(1, 2, 1000000);
// 	printf("%f\n", proportion);

// 	double* proportions = P_approx_1(1000000);
// 	print_floatlist(proportions, 6);
// 	return 0;
// }