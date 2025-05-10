## Tâche C.12 — Calculs supplémentaires : Loi jointe et probabilité d'inégalité

### Objectif

Calculer la loi jointe du couple \(((C^1_1, C^1_2), (C^2_1, C^2_2))\) puis en déduire :

\[
\mathbb{P}(C^1_2 \geq C^2_2)
\]

---

### Loi jointe

On note les mains possibles sous forme de lettres :

- A = (1,1)
- B = (1,2)
- C = (1,3)
- D = (2,2)
- E = (2,3)
- F = (3,3)

Liste des couples \((h^1, h^2)\) et leur probabilité :

- \(P(A, D) = \frac{1}{15} \cdot \frac{1}{6}\)
- \(P(A, E) = \frac{1}{15} \cdot \frac{2}{3}\)
- \(P(A, F) = \frac{1}{15} \cdot \frac{1}{6}\)

- \(P(B, B) = \frac{4}{15} \cdot \frac{1}{6}\)
- \(P(B, C) = \frac{4}{15} \cdot \frac{1}{3}\)
- \(P(B, E) = \frac{4}{15} \cdot \frac{1}{3}\)
- \(P(B, F) = \frac{4}{15} \cdot \frac{1}{6}\)

- \(P(C, B) = \frac{4}{15} \cdot \frac{1}{3}\)
- \(P(C, C) = \frac{4}{15} \cdot \frac{1}{6}\)
- \(P(C, D) = \frac{4}{15} \cdot \frac{1}{6}\)
- \(P(C, E) = \frac{4}{15} \cdot \frac{1}{3}\)

- \(P(D, A) = \frac{1}{15} \cdot \frac{1}{6}\)
- \(P(D, C) = \frac{1}{15} \cdot \frac{2}{3}\)
- \(P(D, F) = \frac{1}{15} \cdot \frac{1}{6}\)

- \(P(E, A) = \frac{4}{15} \cdot \frac{1}{6}\)
- \(P(E, B) = \frac{4}{15} \cdot \frac{1}{3}\)
- \(P(E, C) = \frac{4}{15} \cdot \frac{1}{3}\)
- \(P(E, E) = \frac{4}{15} \cdot \frac{1}{6}\)

- \(P(F, A) = \frac{1}{15} \cdot \frac{1}{6}\)
- \(P(F, B) = \frac{1}{15} \cdot \frac{2}{3}\)
- \(P(F, D) = \frac{1}{15} \cdot \frac{1}{6}\)

---

###  Calcul de la probabilité

On veut la probabilité que **la plus grande carte de J1 soit supérieure ou égale** à celle de J2 :

\[
\mathbb{P}(C^1_2 \geq C^2_2)
\]

On sélectionne les couples où \(C^1_2 \geq C^2_2\). Cela donne :

\[
\mathbb{P}(C^1_2 \geq C^2_2) = \frac{1}{15}( \frac{1}{6} + \frac{2}{3} + \frac{1}{6} ) + \frac{4}{15}( \frac{1}{6} + \frac{1}{3} + \frac{1}{6} + \frac{1}{6} + \frac{1}{3} ) + \frac{4}{15}( \frac{1}{3} + \frac{1}{6} + \frac{1}{6} + \frac{1}{3} )
\]

\[
= \frac{1}{15}(1) + \frac{4}{15}(\frac{7}{6}) + \frac{4}{15}(\frac{7}{6}) = \frac{1}{15} + \frac{28}{90} + \frac{28}{90} = \frac{59}{90}
\]

---

### Résultat final

\[
\boxed{\mathbb{P}(C^1_2 \geq C^2_2) = \frac{59}{90} \approx 0.656}
\]

