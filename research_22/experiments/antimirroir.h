#ifndef __ANTIMIRROIR_H__
#define __ANTIMIRROIR_H__

#include "../../include/board.h" // pour le type board
#include "../../include/player.h" // pour le type player


/**
 * \brief Implémentation de la stratégie antimirroir
 * @attention En fonction du nombre de carte à jouer renvoyé, il faudra faire plusieurs appels
 * à cette fonction pour les cartes à jouer
 * \param gameboard le plateau de la partie actuelle
 * \param mode le mode de la fonction:
 * modes : 
 *  - 0: 1er pari
 *  - 1: 2ème pari
 *  - 2: nombre de carte à jouer
 *  - 3: carte à jouer
 * \param joueuse la joueuse qui utilise la stratégie
 * \param opponent_team l'id de l'équipe adversaire
 * \return la décision correspondant au mode suivant la stratégie antimirroir 
 */
int antimirroir(board, int, player, int);

#endif // __ANTIMIRROIR_H__