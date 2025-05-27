/*Vithuson Vaithilingam*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../lot_c/tache3.h"
#include "../lot_c/tache6.h"

int* manche_1(int i,int j,int p_1,int q_1){
    int* main=main_J2(i,j);
    int* G=malloc(2 * sizeof(int));
    G[0]=0;
    G[1]=0;
    if (p_1==0 && q_1==0){
        if (i<main[0]){
            G[0]+=1;
        }
        else if (i>main[0]){
            G[1]+=1;
        }
    }
    if (p_1==0 && q_1==1){
        if (i<main[1]){
            G[0]+=1;
            G[1]+=1;
        }
    }
    if (p_1==1 && q_1==0){
        if (j> main[0]){
            G[0]+=1;
            G[1]+=1;
        }
    }
    if (p_1==1 && q_1==1){
        if (j>main[1]){
            G[0]+=1;
        }
        else if (j<main[1]){
            G[1]+=1;
        }
    }
    free(main);
    return G;
}

double* P_approx_G1(int i, int j, int p_1,int q_1,int n){
    int* manche;
    double* proportion=malloc(4 * sizeof(double));
    for (int k=0;k<4;k++){
        proportion[k]=0.0;
    }
    for(int d=0;d<n;d++){
        manche=manche_1(i,j,p_1,q_1);
        if (manche[0]==0 && manche[1]==0){
            proportion[0]+=1; //[0,0]
        }
        else if (manche[0]==0 && manche[1]==1){
            proportion[1]+=1;//[0,1]
        }
        else if (manche[0]==1 && manche[1]==0){
            proportion[2]+=1;//[1,0]
        }
        else if (manche[1]==1 && manche[1]==1){
            proportion[3]+=1;//[1,1]
        }
        free(manche);
    }
    for (int k = 0; k < 4; k++) {
            proportion[k] /= n;
        }
    return proportion;
}

double E_approx_G1_J1(int i, int j, int p_1,int q_1,int n){
    double* proportion2=P_approx_G1(i,j,p_1,q_1,n);
    double gain;
    gain=proportion2[2]+proportion2[3];
    free(proportion2);
    return gain;

}

double E_approx_G1_J2(int i, int j, int p_1,int q_1,int n){
    double* proportion2=P_approx_G1(i,j,p_1,q_1,n);
    double gain;
    gain=proportion2[2]+proportion2[3];
    free(proportion2);
    return gain;

}

int main(){
    int i=1;
    int j=2;
    int p_1=1;
    int q_1=0;
    int n=1000;
    /*double* scores=manche_1(i,j,p_1,q_1);
    printf("%d\n",scores[0]);
    printf("%d\n",scores[1]);
    free(scores);
    
    double* resultat=P_approx_G1(i,j,p_1,q_1,n);
    printf("%.4f\n",resultat[0]);
    printf("%.4f\n",resultat[1]);
    printf("%.4f\n",resultat[2]);
    printf("%.4f\n",resultat[3]);
    free (resultat);
    */
    double* resultat=P_approx_G1(i,j,p_1,q_1,n);
    double r1=E_approx_G1_J1(i,j,p_1,q_1,n);
    double r2=E_approx_G1_J2(i,j,p_1,q_1,n);
    printf("%f\n",r1);
    printf("%f\n",r2);
    free(resultat);
    return 0;
}