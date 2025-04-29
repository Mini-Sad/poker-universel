// etude_empirique_de_la_main_de_J2.h
#ifndef ETUDE_EMPIRIQUE_DE_LA_MAIN_DE_J2_TC9_H
#define ETUDE_EMPIRIQUE_DE_LA_MAIN_DE_J2_TC9_H

// Simulates a random hand for J2 without constraints
int* main_J2_incond(void);

// Approximates P(J2 gets exactly (i',j')) over n random simulations
double P_approx_2_main(int i, int j, int n);

// Approximates the full distribution of J2 hands over n simulations
// Returns a dynamically allocated array of size 6 corresponding to:
// (1,1), (1,2), (1,3), (2,2), (2,3), (3,3)
double* P_approx_2(int n);

#endif // ETUDE_EMPIRIQUE_DE_LA_MAIN_DE_J2_TC9_H
