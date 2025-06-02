#include <stdlib.h>
#include <stdio.h>
#include "../include/card.h"

struct card{
    int valeur;//valeur de la carte
    int id; //identifiant de la carte
    color couleur;
};

static int suivant=0;
static card* tableau=NULL;
static int nombre=0;

card create_card(){
    card nouveau=malloc(sizeof(struct card)); //Allocation de la mémoire pour créer une nouvelle carte
    if (nouveau==NULL){
        return NULL;
    }
    nouveau->valeur=0; //carte sans valeur
    nouveau->id=suivant++; //identifiant unique
    nouveau->couleur = RED;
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
        if (tableau[i]->id == gamecard->id){
            free(gamecard);//Libération de la mémoire allouée
            for (int j=i;j<nombre-1;j++){
                tableau[j]=tableau[j+1];//Décaler de 1 place les élements du tableau
            }
            nombre--;
            if (nombre>0){
                card* tableau2=realloc(tableau,(nombre)*sizeof(card));//Réallouer de la mémoire
                if(tableau2!=NULL){
                    tableau=tableau2;//nouvelle liste
                }
            }else{
                free(tableau);
                tableau=NULL;
            }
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

color get_card_color(card gamecard){
    if (gamecard==NULL){
        return RED;
    }
    return gamecard->couleur; //retourne  la couleur de la carte.
}

void set_card_color(card gamecard,color col){
    if (gamecard==NULL){
        return ;
    }
    gamecard->couleur=col;
}