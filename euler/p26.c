#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define LIMITE 1000

typedef struct {
    int valeur;
    int dividende;
} decimale;

int augmente(int a, int n) {
    while (a < n) {
        a *= 10;
    }
    return a;
}

int cycle_recurrent(int n) {
    decimale* digits = malloc(LIMITE * sizeof(decimale));
    int index = 0;
    int reste = augmente(1, n);

    while (1) {
        assert(index < LIMITE);

        // reste = diviseur * n + nouveau_reste
        int nouveau_reste = reste % n;
        int diviseur = (reste - nouveau_reste) / n;

        if (nouveau_reste == 0) {
            free(digits);
            return -1;
        }

        for (int i = 0; i < index; i++) {
            if (digits[i].dividende == reste && digits[i].valeur == diviseur) {
                free(digits);
                return index - i;
            }
        }

        digits[index].dividende = reste;
        digits[index].valeur = diviseur;
        
        reste = augmente(nouveau_reste, n);

        index++;
    }
}

int main() {
    int maximum = 3;
    int maximum_taille = 1;

    for (int d = 10; d < 1000; d++) {
        int taille = cycle_recurrent(d);

        if (taille != -1 && taille > maximum_taille) {
            maximum = d;
            maximum_taille = taille;
        }

        printf(" - %d\n", d);
    }

    printf("d = %d; longueur = %d\n", maximum, maximum_taille);
}