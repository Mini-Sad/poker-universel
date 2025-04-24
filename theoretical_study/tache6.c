#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "etude-empirique-de-la-main-de-J1.h"
#include "tache6.h"

void swap(int* a, int* b); 


int* distrib2(int* pioche) {
	int r, i1, i2;
	int* valeurs = malloc(2 * sizeof(int));

	r = rand();
	i1 = r % 4;
	r = rand();
	i2 = r % 3;

	if (i1 <= i2) {
		i2++;
		swap(&i1, &i2);
	}

	valeurs[0] = pioche[i2];
	valeurs[1] = pioche[i1];
	return valeurs;
}


int* main_J2(int i,int j){
    int pioche[6] = {1, 1, 2, 2, 3, 3};
    int nouvelle_pioche[4];
    int k=0;
    int count1=0;
    int count2=0;
    for (int a=0;a<6;a++){
        if (pioche[a]==i && count1<1){
            count1++;
        }
        else if (pioche[a]==j && count2<1){
            count2++;
        }
        else{
            nouvelle_pioche[k++]=pioche[a];
        }
    }
    return distrib2(nouvelle_pioche);
}


double P_approx_2_1_main(int i1,int j1,int i,int j,int n){
    double proportion=0;
    int* main2;

	for (int d = 0; d < n; d++) {
         main2 = main_J2(i,j);
        if ((main2[0] == i1)&&(main2[1] == j1) ){
            proportion++;
        }
        free(main2);
	}
    return proportion/n;
}



double* P_approx_2_1(int i, int j, int n) {
    double* proportion = malloc(6 * sizeof(double));

    int* main1;
    int* main2;
    int condition = 0;

    for (int d = 0; d < n; d++) {
        main1 = main_J1();
        if (main1[0] == i && main1[1] == j) {
            condition++;
            main2 = main_J2(i, j);

            if (main2[1] == 1) {
                proportion[0] += 1; // cas (1, 1)
            } else if (main2[0] == 3) {
                proportion[5] += 1; // cas (3, 3)
            } else if (main2[0] == 1) {
                if (main2[1] == 2) proportion[1] += 1; // cas (1, 2)
                else proportion[2] += 1; // cas (1, 3)
            } else { // main2[0] == 2
                if (main2[1] == 2) proportion[3] += 1; // cas (2, 2)
                else proportion[4] += 1; // cas (2, 3)
            }

            free(main2);
        }
        free(main1);
    }

    if (condition == 0) {
        for (int k = 0; k < 6; k++) {
            proportion[k] = 0.0;
        }
    } else {
        for (int k = 0; k < 6; k++) {
            proportion[k] /= condition;
        }
    }

    return proportion;
}


void print_intlist(int* list, int size) {
    for (int i = 0; i < size; i++) {
        printf("[%d] -> ", list[i]);
    }
    printf("[]\n");
}


void print_floatlist(double* list, int size) {
    for (int i = 0; i < size; i++) {
       printf("[%f] -> ", list[i]);
    }
    printf("[]\n");
}

int main() {
    srand(time(NULL));
   

    int* main1 = main_J1();
   print_intlist(main1, 2);
   int* main2=main_J2(main1[0],main1[1]);
   print_intlist(main2,2);

   double proportion = P_approx_2_1_main(2,3,1,1, 100000);
   printf("%f\n", proportion);
   


    double* proportions = P_approx_2_1(1,3,100000);
    print_floatlist(proportions, 6);
}