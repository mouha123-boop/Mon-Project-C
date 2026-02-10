#include <stdio.h>
#include <stdlib.h>
#define MAX 20

void Afficher_candidats(int Tp[], int nc) {
    int i, j, nb;
    for (i = 0; i < nc - 1; i++) {
        for (j = i + 1; j < nc; j++) {
            if  (Tp[i] > Tp[j]) {
                nb = Tp[i];
                Tp[i] = Tp[j];
                Tp[j] = nb;
            }
        }
    }
    printf("\nClassement des candidats par (ordre croissant) :\n");
    for (i = 0; i < nc; i++) {
        printf("Candidat %d : %d voix\n", i + 1, Tp[i]);
    }
}
void trier_tableau(int T[], int n) {
    int i, j, tmp;
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (T[i] < T[j]) {
                tmp = T[i];
                T[i] = T[j];
                T[j] = tmp;
            }
}
void top3_des_zones(int bn[], int n) {
    int i;
    trier_tableau(bn, n);
    printf("Top 3 zones avec le plus de bulletins nuls :\n");
    for (i = 0; i < 3 && i < n; i++)
        printf("Zone %d : %d bulletins nuls\n", i + 1, bn[i]);
}

float taux_participation(int nv, int ne) {
    if (ne == 0) return 0;
    float taux = ((float)nv / ne) * 100;
    return (taux > 100) ? 100 : taux;
}

float pourcentage_sve(int sve, int nv) {
    if (nv == 0) return 0;
    float pourcentage = ((float)sve / nv) * 100;
    return (pourcentage > 100) ? 100 : pourcentage;
}

int main() {
    int r, d, c, nc, cv, bv;
    int i, j, k, l, m, n;
    int bn, sve, nv, ne,nb;
    float TPN;

    int Nb_VX[14];
    int T_V_cand[10];
    int T_bn_region[14];
    int T_nv_region[14];
    int total_nv = 0;
    int total_sve = 0;
    int total_bn = 0;
    int BN_regions[MAX] = {0};


    printf("Saisi le nombre de regions : ");
    scanf("%d", &r);
        if (r > MAX) {
    printf("Erreur : le nombre de régions ne peut pas dépasser %d\n", MAX);
    return 1;
}
    printf("Saisi le nombre de candidats : ");
    scanf("%d", &nc);
if (nc > 10) {
    printf("Erreur : le nombre de candidats ne peut pas dépasser 10\n");
    return 1;
}

    printf(" Saisi le nombre total d'electeurs : ");
    scanf("%d", &ne);

    for(i = 0; i < nc; i++) {
        T_V_cand[i] = 0;
    }
    for(i = 0; i < r; i++) {
        T_bn_region[i] = 0;
        T_nv_region[i] = 0;
    }

    for(i = 0; i < r; i++) {
        printf("\nRegion %d\n", i+1);
        printf("Saisi le nombre de departements : ");
        scanf("%d", &d);

        for(j = 0; j < d; j++) {
            printf("\nDepartement %d\n", j+1);
            printf("Saisi le nombre de communes : ");
            scanf("%d", &c);

            for(k = 0; k < c; k++) {
                printf("\nCommune %d\n", k+1);
                printf("Saisi le nombre de centres : ");
                scanf("%d", &cv);

                for(l = 0; l < cv; l++) {
                    printf("\nCentre %d\n", l+1);
                    printf("Saisi le nombre de bureaux : ");
                    scanf("%d", &bv);

                    for(m = 0; m < bv; m++) {
                        printf("\nBureau %d\n", m+1);
                        printf("Saisi le nombre de bulletins nuls : ");
                        scanf("%d", &bn);
                        printf(" Saisi le nombre de Suffrages valablement exprimes : ");
                        scanf("%d", &sve);

                        nv = bn + sve;
                        T_bn_region[i] = T_bn_region[i] + bn;
                        T_nv_region[i] = T_nv_region[i] + nv;
                        total_bn += bn;
                        total_sve += sve;
                        total_nv += nv;

                        for(n = 0; n < nc; n++) {
                            printf("Saisi les voix du candidat %d : ", n+1);
                            scanf("%d", &Nb_VX[n]);
                            T_V_cand[n] += Nb_VX[n];
                        }
                    }
                }
            }
        }
    }
    for(i = 0; i < r; i++) BN_regions[i] = T_bn_region[i];


    printf("\n=== RESULTATS NATIONAUX ===\n");

    printf("\nStatistiques :\n");
    printf("Total votants : %d\n", total_nv);
    printf("Total bulletins nuls : %d\n", total_bn);
    printf("Total SVE : %d\n", total_sve);

    printf("\nTaux de participation national : %.3f%%\n", taux_participation(total_nv, ne));
    printf("Pourcentage SVE national : %.3f%%\n", pourcentage_sve(total_sve, total_nv));

    printf("\nVoix par candidat (non triees) :\n");
    for(i = 0; i < nc; i++) {
        printf("Candidat %d : %d voix\n", i+1, T_V_cand[i]);
    }


    Afficher_candidats(T_V_cand, nc);
    top3_des_zones(BN_regions, r);


    return 0;
}
