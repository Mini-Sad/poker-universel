#include <stdlib.h>
#include <stdio.h>
#include "../include/card.h"

struct card{
    int valeur;//valeur de la carte
    int id; //identifiant de la carte
    color couleur;
    card_type type; // E.4 Type of the card, either normal or special
    special_effect effect; // E.4 Only valid if type == CARD_SPECIAL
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

// E.4
card create_special_card(special_effect id) {
    card c = create_card();
    if (c != NULL) {
        c->type = CARD_SPECIAL;
        c->effect = id;
        c->valeur = 0;          // Always 0 points
        c->couleur = -1;        // No color
    }
    return c;
}

// E.4
int is_special(card c) {
    if (c == NULL) {
        return 0; // NULL is not a special card
    }
    return (c->type == CARD_SPECIAL);
}

// E.4
special_effect get_special_effect(card c) {
    if (c == NULL || !is_special(c)) {
        return NONE; // Return NONE if the card is NULL or not special
    }
    return c->effect; // Return the special effect of the card
}

// E.4
const char* get_special_name(card c) {
    if (c == NULL || !is_special(c)) {
        return "Normal"; // Return "Normal" if the card is NULL or not special
    }
    static const char* names[NUM_SPECIAL_CARDS] = {
        "None", "Thuy Vo", "David Roussel", "Abass Sagna", "Renaud Rioboo",
        "Kevin Goilard", "Laurence Bourard", "Anne-Laure Ligozat", "Vincent Fagnon",
        "Valentin Honoré", "Fetia Bannour", "Christophe Mouilleron",
        "Djibril Dembele", "Lucienne Pacave", "Lawanda Gaydu", "Mathilde Mougeot",
        "Dimitri Watel", "Cyril Benezet", "Marie Szafranski"
    };
    return names[c->effect];
}

// E.4
const char* get_special_description(card c) {
    if (!is_special(c)) return "Regular card.";
    static const char* desc[NUM_SPECIAL_CARDS] = {
        "None",
        "Turns any played card into a red 1 (no effect if target is special).",
        "Turns any played card into a black 2 (no effect if target is special).",
        "Turns any played card into a colorless 3 (ignored for red/black bets).",
        "Turns any played card into a red 4 (no effect if target is special).",
        "Turns any played card into a black 5 (no effect if target is special).",
        "Inverts everyone's bets.",
        "Redistributes all previously set aside cards randomly.",
        "Value 2 cards become 5, and vice versa (only this round).",
        "Adds an extra round after this one.",
        "Removes one round (may end the game early).",
        "If sum of cards is prime, you win your bet.",
        "Choose a card played this round and set it aside.",
        "Put a card from set-aside pile in front of an opponent.",
        "Put a card from set-aside pile in front of yourself.",
        "Bets this round give double points.",
        "Change all bets to black.",
        "Change all bets to red.",
        "Change all bets to multicolor."
    };
    return desc[c->effect];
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