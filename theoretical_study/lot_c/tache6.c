#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache3.h"
#include "tache6.h"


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

    int* main = distrib(nouvelle_pioche, 4);

	if (main[0] > main[1]) {
		int tmp = main[0];
		main[0] = main[1];
		main[1] = tmp;
	}

    return main;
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
    int* main2;

    for (int d = 0; d < n; d++) {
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

 
    for (int k = 0; k < 6; k++) {
            proportion[k] /= n;
        }
    

    return proportion;
}


// void print_intlist(int* list, int size) {
//     for (int i = 0; i < size; i++) {
//         printf("[%d] -> ", list[i]);
//     }
//     printf("[]\n");
// }


// void print_floatlist(double* list, int size) {
//     for (int i = 0; i < size; i++) {
//        printf("[%f] -> ", list[i]);
//     }
//     printf("[]\n");
// }

// int main() {
//     srand(time(NULL));
    
//     for (int i = 0; i < 100; i++) {
//         int* main2=main_J2(1,3);
//         print_intlist(main2,2);
//     }

//     double proportion = P_approx_2_1_main(2,3,1,1, 100000);
//     printf("%f\n", proportion);
   

//     double* proportions = P_approx_2_1(2,3,100000);
//     print_floatlist(proportions, 6);
// }
