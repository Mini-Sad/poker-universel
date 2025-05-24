# Tâche F.6 - Etude théorique des stratégies mixtes en première manche

On suppose que si une joueuse parie Victoire (V), elle joue la carte de plus haute valeur dont elle dispose.
Inversement, si une joueuse parie Défaite (D), elle joue la carte de valeur la plus basse dont elle dispose.

On suppose que J1 a la main $(2,3)$.

Dans ce cas, J2 peut avoir une main parmi $\set{(1,1);(1,2);(1,3);(2,3)}$ avec pour probabilité $\frac{1}{6}, \frac{1}{3}, \frac{1}{3}, \frac{1}{6}$ respectivement.

---

### 1. Pour toute stratégie $q_1$ de J2, trouvons la meilleure réponse de J1 si J2 joue la stratégie $q_1$, c'est à dire la stratégie $p_1(q_1)$ de J1 permettant de maximiser son espérance de gains.

On procède cas par cas :
- cas: J2 parie (V) :
  -  $P(\text{J2 joue une carte de valeur 1}) = \frac{1}{6}$
  -  $P(\text{J2 joue une carte de valeur 2}) = \frac{1}{3}$
  -  $P(\text{J2 joue une carte de valeur 3}) = \frac{1}{2}$

  Dans ce cas, J1 gagne en moyenne $\frac{1}{2}$ point en pariant (V) et en jouant sa carte de valeur 3, et $\frac{1}{2}$ point en pariant (D) et en jouant sa carte de valeur 2.
  
  $\rightarrow$ J1 n'a aucun avantage à jouer une stratégie particulière dans ce cas.


- cas: J2 parie (D) :
  -  $P(\text{J2 joue une carte de valeur 1}) = \frac{5}{6}$
  -  $P(\text{J2 joue une carte de valeur 2}) = \frac{1}{6}$
  -  $P(\text{J2 joue une carte de valeur 3}) = 0$

  Dans ce cas, J1 gagne en moyenne 1 point en pariant (V), et aucun point en pariant (D).
  
  $\rightarrow$ J1 a plutôt avantage a parier victoire.


Intuitivement, la meilleure stratégie de J1 est de tout le temps parier victoire lors de la première manche. C'est-à-dire :
$$
    p_1(q_1) = 1
$$


Mathématiquement, on veut maximiser l'espérence de gain de J1 en fonction de $p_1$ :
$$
\begin{split}
  E[G^1_1](p_1) &= q_1 (\frac{1}{2} p_1 + \frac{1}{2} (1- p_1)) + (1 - q_1)(1 \cdot p_1 + 0 \cdot (1 - p_1)) \\
  &= \frac{1}{2} q_1 + (1 - q_1) p_1
\end{split}
$$
On a une fonction affine en $p_1$ avec un coefficient directeur positif (car $1 - q_1 \geq 0$), donc l'espérence est maximale quand $p_1 = 1$

---

### 2. Pour toute stratégie $p_1$ de J1, trouvons la meilleure réponse de J2 si J1 joue la stratégie $p_1$, c'est à dire la stratégie $q_1(p_1)$ de J2 permettant de maximiser son espérance de gains.

On procède de la même manière :
- J2 parie (V) :
  -  $P(\text{J2 joue une carte de valeur 1}) = \frac{1}{6}$
  -  $P(\text{J2 joue une carte de valeur 2}) = \frac{1}{3}$
  -  $P(\text{J2 joue une carte de valeur 3}) = \frac{1}{2}$

  Dans ce cas, J2 gagne en moyenne aucun point quand J1 parie (V) et joue sa carte de valeur 3, et $\frac{1}{2}$ point quand J1 parie (D) et joue sa carte de valeur 2.

  $\rightarrow$ Dans ce cas, J2 gagne en moyenne $\frac{1}{2} (1 - p_1)$ point.


- J2 pari (D) :
  -  $P(\text{J2 joue une carte de valeur 1}) = \frac{5}{6}$
  -  $P(\text{J2 joue une carte de valeur 2}) = \frac{1}{6}$
  -  $P(\text{J2 joue une carte de valeur 3}) = 0$

  Dans ce cas, J2 gagne en moyenne 1 point quand J1 parie (V), et $\frac{5}{6}$ point quand J1 parie (D).
  
  $\rightarrow$ Dans ce cas, J2 gagne en moyenne $p_1 + \frac{5}{6} (1 - p_1)$ point.

Intuitivement la meilleure stratégie de J2 est de tout le temps parier (D) lors de la première manche. C'est-à-dire :
$$
    q_1(p_1) = 0
$$


Mathématiquement, on veut maximiser l'espérence de gain de J2 en fonction de $q_1$ :
$$
\begin{split}
  E[G^2_1](q_1) &= q_1 \cdot \frac{1}{2} (1 - p_1) + (1 - q_1)(p_1 + \frac{5}{6} (1 - p_1)) \\
  &= q_1 \cdot \frac{1}{2} (1 - p_1) + \frac{1}{6} (1 - q_1)(5 + p_1) \\
  &= q_1 \cdot \frac{1}{2} (1 - p_1) + \frac{1}{6} (5 + p_1) - \frac{1}{6} q_1 (5 + p_1) \\
  &= q_1 \cdot \frac{1}{6} (-2 - 4p_1) + \frac{1}{6} (5 + p_1) \\
  &= -q_1 \cdot \frac{1}{3} (1 + 2p_1) + \frac{1}{6} (5 + p_1)
\end{split}
$$
On a une fonction affine en $q_1$ avec un coefficient directeur négatif donc l'espérence est maximale quand $q_1 = 0$

---

### 3. Déterminons s'il existe un couple $(p_1^*, q_1^*)$ tel que $p_1^*$ soit la meilleure réponse de J1 si J2 joue la stratégie $q_1^*$, et tel que $q_1^*$ soit la meilleure réponse de J2 si J1 joue la stratégie $p_1^*$.

La stratégie trouvée précédement pour J1 ne dépend pas de la stratégie de J2 et de même, la stratégie de J2 ne dépend de celle de J1. Ainsi, le couple trouvé précédement est le couple recherché. L'équilibre de Nash est : 
$$
    (p_1^*, q_1^*) = (1, 0)
$$

Remarque: Dans ce cas, les espérences de gain des joueuses sont :
$$
    E[G^1_1] = \frac{1}{2} \times 0 + (1 - 0) 1 = 1 \\
    E[G^2_1] = -0 \cdot \frac{1}{3} (1 + 2 \cdot 1) + \frac{1}{6} (5 + 1) = 1
$$

Les espérances de gain des deux joueuses sont égales, ce qui correspond au fait que les stratégies choisies sont optimales contre la stratégie de l'autre joueuse.