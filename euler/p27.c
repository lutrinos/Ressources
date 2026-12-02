#include <stdbool.h>
#include <stdio.h>

#define LARGEUR 1000
#define BORNE (LARGEUR*LARGEUR*2 + LARGEUR)

bool est_premier[BORNE] = {};

void eratosthene() {

    // Initialisation
    for (int i = 0; i < BORNE; i++) est_premier[i] = true;
    est_premier[0] = false;
    est_premier[1] = false;

    // Algorithme
    for (int d = 2; d < BORNE; d++) {
        if (!est_premier[d]) continue;

        int v = d*2;
        while (v < BORNE) {
            est_premier[v] = false;
            v += d;
        }
    }
}

int main() {
    eratosthene();

    int max_a = 1;
    int max_b = 41;
    int max_taille = 40;

    for (int a = - LARGEUR; a < LARGEUR; a++) {
        for (int b = - LARGEUR; b <= LARGEUR; b++) {
            int n = 0;

            while (est_premier[n*n + a*n + b]) {
                n++;
            }

            if (n > max_taille) {
                max_a = a;
                max_b = b;
                max_taille = n;
            }
        }

        printf(" - a = %d\n", a);
    }

    printf("a = %d; b = %d; n = %d\n a * b = %d\n", max_a, max_b, max_taille, max_a * max_b);
}