#ifndef __ANTIMIRROIR_H__
#define __ANTIMIRROIR_H__

/**
 * \brief Implémentation de la stratégie antimirroir
 * \param gameboard le plateau de la partie actuelle
 * \param mode le mode de la fonction:
 * modes : 
 *  - 0: 1er pari
 *  - 1: 2ème pari
 *  - 2: nombre de carte à jouer
 *  - 3: carte à jouer
 * \param joueuse la joueuse qui utilise la stratégie
 * \param opponent_team l'id de l'équipe adversaire
 */
int antimirroir(board, int, player, int);

#endif // __ANTIMIRROIR_H__