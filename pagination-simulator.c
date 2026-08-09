
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int present;
    int cadre;
    int reference;
} EntreePage;

typedef struct {
    int page;   
} Cadre;


EntreePage *table_pages;
Cadre      *table_cadres;
int         nb_pages;
int         nb_cadres;
int         fifo_ptr;
int        *lru_temps;
int         temps_global;


int Default(int p) {
    return !table_pages[p].present;
}

int Libre(void) {
    for (int i = 0; i < nb_cadres; i++)
        if (table_cadres[i].page == -1)
            return i;
    return -1;
}

void SwapIn(int page, int cadre) {
    table_pages[page].present   = 1;
    table_pages[page].cadre     = cadre;
    table_pages[page].reference = 1;
    table_cadres[cadre].page    = page;
}

void SwapOut(int page, int cadre) {
    table_pages[page].present   = 0;
    table_pages[page].cadre     = -1;
    table_pages[page].reference = 0;
    table_cadres[cadre].page    = -1;
}

int FIFO(void) {
    int v = fifo_ptr;
    fifo_ptr = (fifo_ptr + 1) % nb_cadres;
    return v;
}

int LRU(void) {
    int v = 0;
    for (int i = 1; i < nb_cadres; i++)
        if (lru_temps[i] < lru_temps[v])
            v = i;
    return v;
}

int SCC(void) {
    while (1) {
        int p = table_cadres[fifo_ptr].page;
        if (table_pages[p].reference == 0) {
            int v = fifo_ptr;
            fifo_ptr = (fifo_ptr + 1) % nb_cadres;
            return v;
        }
        table_pages[p].reference = 0;
        fifo_ptr = (fifo_ptr + 1) % nb_cadres;
    }
}

/* ---- Affichage ---- */

void afficher_etat(void) {
    printf("  Cadres : [");
    for (int i = 0; i < nb_cadres; i++) {
        if (table_cadres[i].page == -1)
            printf("  -");
        else
            printf(" %2d", table_cadres[i].page);
        if (i < nb_cadres - 1) printf(" |");
    }
    printf(" ]\n");
}

/* ---- Simulation ---- */

void simuler(int *refs, int nb_refs, int algo) {
    for (int i = 0; i < nb_pages; i++) {
        table_pages[i].present   = 0;
        table_pages[i].cadre     = -1;
        table_pages[i].reference = 0;
    }
    for (int i = 0; i < nb_cadres; i++)
        table_cadres[i].page = -1;

    fifo_ptr     = 0;
    temps_global = 0;
    memset(lru_temps, 0, nb_cadres * sizeof(int));

    const char *noms[] = {"FIFO", "LRU", "Seconde Chance"};
    printf("\n=== %s ===\n", noms[algo]);

    int defauts = 0;

    for (int i = 0; i < nb_refs; i++) {
        int p = refs[i];
        printf("Ref %d : ", p);

        if (!Default(p)) {
            table_pages[p].reference = 1;
            lru_temps[table_pages[p].cadre] = ++temps_global;
            printf("deja en memoire  ");
        } else {
            defauts++;
            int c = Libre();

            if (c != -1) {
                printf("defaut -> cadre %d  ", c);
                SwapIn(p, c);
                lru_temps[c] = ++temps_global;
            } else {
                int v;
                if      (algo == 0) v = FIFO();
                else if (algo == 1) v = LRU();
                else                v = SCC();

                printf("defaut -> remplace page %d (cadre %d)  ",
                       table_cadres[v].page, v);
                SwapOut(table_cadres[v].page, v);
                SwapIn(p, v);
                lru_temps[v] = ++temps_global;
            }
        }

        afficher_etat();
    }

    printf("Total defauts : %d\n", defauts);
}

/* ---- Main ---- */

int main(void) {
    printf("Nombre de pages logiques  : ");
    scanf("%d", &nb_pages);

    printf("Nombre de cadres          : ");
    scanf("%d", &nb_cadres);

    printf("Nombre de references      : ");
    int nb_refs;
    scanf("%d", &nb_refs);

    int *refs = malloc(nb_refs * sizeof(int));
    printf("Chaine de references      : ");
    for (int i = 0; i < nb_refs; i++)
        scanf("%d", &refs[i]);

    printf("Algorithme (0=FIFO 1=LRU 2=SCC 3=Tous) : ");
    int choix;
    scanf("%d", &choix);

    table_pages  = malloc(nb_pages  * sizeof(EntreePage));
    table_cadres = malloc(nb_cadres * sizeof(Cadre));
    lru_temps    = malloc(nb_cadres * sizeof(int));

    if (choix >= 0 && choix <= 2)
        simuler(refs, nb_refs, choix);
    else
        for (int a = 0; a < 3; a++)
            simuler(refs, nb_refs, a);

    free(refs);
    free(table_pages);
    free(table_cadres);
    free(lru_temps);

    return 0;
}