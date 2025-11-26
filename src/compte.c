#include<stdio.h>
#include"../include/compte.h"
Compte creer_compte(int numero, const char *titulaire, double solde, const char *date_creation) {
    Compte nouveau_compte;
    nouveau_compte.numero = numero;
    snprintf(nouveau_compte.titulaire, sizeof(nouveau_compte.titulaire), "%s", titulaire);
    nouveau_compte.solde = solde;
    snprintf(nouveau_compte.date_creation, sizeof(nouveau_compte.date_creation), "%s", date_creation);
    return nouveau_compte;
}
void afficher_compte(const Compte *compte) {
    printf("----- Details du Compte -----\n");
    printf("Compte Numero: %d\n", compte->numero);
    printf("Titulaire: %s\n", compte->titulaire);
    printf("Solde: %.2f\n", compte->solde);
    printf("Date de Creation: %s\n", compte->date_creation);
    printf("-----------------------------\n");
}
double consulterSolde(const Compte* c) {
    return c->solde;
}
void modifierCompte(Compte* c) {
    FILE *f = fopen("data/comptes.dat", "r+b");
    if (f == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }
    Compte temp;
    fseek(f, 2*sizeof(int), SEEK_SET);
    while (fread(&temp, sizeof(Compte), 1, f) == 1){
        if (temp.numero == c->numero) {
        fseek(f, (int) -sizeof(Compte), SEEK_CUR);
        fwrite(&temp, sizeof(Compte), 1, f);
            break;
        }
    }
    fclose(f);
}

