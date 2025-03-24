#include <stdlib.h>
#include <stdio.h>
#include "../include/player.h"
#include "../include/card.h"

struct card{
    int valeur;//valeur de la carte
    int id; //identifiant de la carte
};

static int suivant=0;
card* tableau=NULL;
int nombre=0;

card create_card(){
    card nouveau=malloc(sizeof(struct card)); //Allocation de la mémoire pour créer une nouvelle carte
    if (nouveau==NULL){
        return NULL;
    }
    nouveau->valeur=0; //carte sans valeur
    nouveau->id=suivant++; //identifiant unique
    tableau=realloc(tableau,(nombre + 1)*sizeof(card));
    tableau[nombre]=nouveau;
    nombre++;
    return nouveau;
}



void free_card(card gamecard){
    if (gamecard==NULL){
        return ;
    }
    for (int i=0;i < nombre;i++){//Recherche de la carte
        if (tableau[i]==gamecard){
            free(tableau[i]);//Suppression de la carte
            for (int j=i;j<nombre-1;j++){
                tableau[j]=tableau[j+1];//Décaler de 1 place les élements du tableau
            }
        nombre--;
        if (nombre>0){
            tableau2=realloc(tableau,(nombre)*sizeof(card));//Réallouer de la mémoire
            if(liste_joueurs2!=NULL){
                card* tableau=tableau2;//nouvelle liste
         } 
            }
        else{
            free(tableau);
            tableau=NULL;
        }
    free(gamecard);//Libération de la mémoire allouée
        }
    }
}

int get_card_id(card gamecard){
     if (gamecard==NULL){
        return -1;
    }
    return gamecard->id; //retourne l'identifiant de la carte
}

card get_card_by_id(int id){
    for (int i=0;i<nombre;i++){
        if (tableau[i]->id==id){
            return tableau[i];//retourne la carte dont l'identifiant est id
        }
    }
    return NULL;
}

int get_value(card gamecard){
    if (gamecard==NULL){
        return -1;
    }
    return gamecard->valeur; //retourne  la valeur inscrite sur la carte.
}


void set_value(card gamecard, int value){
    if (gamecard==NULL){
        return ;
    }
    gamecard->valeur=value; //remplace la valeur inscrite sur la carte par la valeur donnée en entrée.
}