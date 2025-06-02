#include <stdlib.h>
#include <stdio.h>
#include "../include/player.h"
#include "../include/card.h"

struct player {
    int id;           // identifiant
    int pari;         // pari
    int carte_main;   // nombres de cartes en main
    int carte_jouees; // nombre de cartes jouées
    card* main;       // tableau contenant les cartes en main
    card* jouees;     // tableau contenant les cartes jouées
    int jetons;       // nombre de jetons disponible
    bet_color couleur_pari; // couleur du pari
};

static int suivant=0; 
static player* liste_joueurs=NULL; //Liste de joueurs
static int nombre=0;


player create_player(void){
    player nouveau=malloc(sizeof(struct player)); //créer un nouveau joueur

    nouveau->id=suivant++;   // créer un identifiant unique
    nouveau->pari=0;         // Initialisation du pari 
    nouveau->carte_main=0;   // Initialisation de la carte en main
    nouveau->carte_jouees=0; // Initialisation des cartes jouées
    nouveau->main=NULL;      // Initialisation du tableau de carte en main
    nouveau->jouees=NULL;    // Initialisation du tableau des cartes jouées
    nouveau->jetons = 20;    // Valeur initiale de jetons


    liste_joueurs=realloc(liste_joueurs,(nombre + 1)*sizeof(player*));//Réallouer de la mémoire pour le tableau
    liste_joueurs[nombre]=nouveau;//Ajouter le nouveau joueur à la liste
    nombre++;//Incrémenter de 1 le nombre de joueurs
    return nouveau;
}

void free_player(player joueuse){
    if (joueuse ==NULL){
        return; 
    }
    free(joueuse->main); //Libération du tableau des cartes en main
    free(joueuse->jouees);//Libération du tableau des cartes jouées

    for (int i=0;i < nombre;i++){ //Recherche du joueur
        if (liste_joueurs[i]->id==joueuse->id){
            free(joueuse); //suppression du joueur
            for (int j=i;j<nombre-1;j++){
                liste_joueurs[j]=liste_joueurs[j+1];//Décaler les élements de 1 place dans la liste
            }
            nombre--;
            if (nombre>0){
                player* liste_joueurs2=realloc(liste_joueurs,(nombre)*sizeof(player*)); //Reallouer de la mémoire pour le joueurs
                if(liste_joueurs2!=NULL){
                    liste_joueurs=liste_joueurs2;//nouvelle liste
                } 
            }else{
                free(liste_joueurs);
                liste_joueurs=NULL;
            }
        }
    }
}

int get_player_id(player joueuse){
    if (joueuse ==NULL){
        return -1;
    }
    return joueuse->id; //retourne l'identifiant de la joueuse
}

player get_player_by_id(int id){
    for (int i=0;i<nombre;i++){//parcours de la liste de joueurs
        if (liste_joueurs[i]->id==id){
            return liste_joueurs[i]; //retourne le joueur dont l'identifiant est id
        }
    }
    return NULL;
}

void add_card_to_hand(player joueuse, card carte){
    if (joueuse ==NULL){
        return;
    }
    joueuse->main=realloc(joueuse->main,(joueuse->carte_main + 1)*sizeof(card)); //Reallouer de la mémoire à main
    if (joueuse->main ==NULL){
        return;
    }
    joueuse->main[joueuse->carte_main]=carte;//Ajout de la carte
    joueuse->carte_main++;//Augmenter de 1 le nombre de cartes en main
}

int get_size_of_hand(player joueuse){
    if (joueuse->main ==NULL){
        return 0;
    }
    return joueuse->carte_main; // retourne le nombre de cartes dns la main de la joueuse
}

card get_card_in_hand(player joueuse, int card_index){
    card carte_vide={0};
    if (joueuse ==NULL){
        return carte_vide;
    }
    return joueuse->main[card_index]; //retourne la carte de la main dont l'index est card_index.
}


void remove_card_from_hand(player joueuse,card carte){
    if (joueuse == NULL || carte == NULL){
        return;
    }

    for (int i = 0; i < joueuse->carte_main; i++){
        if (get_card_id(get_card_in_hand(joueuse, i)) == get_card_id(carte)) {
            for (int j = i; j < (joueuse->carte_main - 1); j++) {
                joueuse->main[j] = joueuse->main[j+1]; //Décaler d'une place les cartes à partir de la position de la carte supprimée
            }
            
            joueuse->carte_main--;
            joueuse->main=realloc(joueuse->main,(joueuse->carte_main )*sizeof(card));
            return;
        }
    }
}



void play_card(player joueuse, card carte){
    if (joueuse ==NULL){
        return;
    }
    joueuse->jouees=realloc(joueuse->jouees,(joueuse->carte_jouees + 1)*sizeof(card)); //Reallouer de la mémoire à jouees
    if (joueuse->jouees ==NULL){
        return;
    }
    
    joueuse->jouees[joueuse->carte_jouees]=carte;//Ajout de la carte
    joueuse->carte_jouees++;//Augmenter de 1 le nombre de cartes jouées


}

int get_number_of_played_cards(player joueuse){
    if (joueuse->main ==NULL){
        return 0;
    }
    return joueuse->carte_jouees; //retourne le nombre de cartes jouées posées sur la table de la joueuse.
}

card get_played_card(player joueuse,int card_index){
    card carte_vide={0};
    if (joueuse ==NULL){
        return carte_vide;
    }
    return joueuse->jouees[card_index]; //retourne la carte jouée et posée sur la table par la joueuse dont l'indice est card_index.
}

void remove_played_card(player joueuse,card carte){
    if (joueuse ==NULL){
        return;
    }

    for (int i = 0; i < joueuse->carte_jouees; i++) { 
        if (get_card_id(get_played_card(joueuse,i)) == get_card_id(carte)) { 
            for (int j = i ; j < (joueuse->carte_jouees-1); j++) {
                joueuse->jouees[j] = joueuse->jouees[j+1];//Décaler d'une place les cartes à partir de la position de la carte supprimée
            }
            joueuse->carte_jouees--;
            joueuse->jouees=realloc(joueuse->jouees,(joueuse->carte_jouees)*sizeof(card));//Réallouer de la mémoire 
            return;
        }
    }
}

int get_slate(player joueuse){
    if (joueuse ==NULL){
        return -1;
    }
    return joueuse->pari; //retourne le pari de la joueuse écrit sur son ardoise
}

void set_slate(player joueuse,int n){
    if (joueuse ==NULL){
        return;
    }
    joueuse->pari=n; // remplace  le pari de la joueuse par le pari codé avec l'entier donné en entrée
}

int get_tokens(player joueuse) {
    if (joueuse == NULL) return -1;
    return joueuse->jetons;
}

void set_tokens(player joueuse, int value) {
    if (joueuse == NULL) return;
    joueuse->jetons = value;
}

bet_color get_bet_color(player joueuse) {
    if (joueuse == NULL){
        return BET_MULTICOLOR;
    } 
    return joueuse->couleur_pari; 
}

void set_bet_color(player joueuse, bet_color couleur) {
    if (joueuse == NULL) {
        return;
    }
    joueuse->couleur_pari = couleur;
}

