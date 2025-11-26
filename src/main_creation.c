#include<stdio.h>
#include<stdlib.h>
#include"../include/compte.h"
#include"../include/fichier.h"


ListeComptes charger(const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    ListeComptes liste;
    fread(&(liste.nombre), sizeof(int), 1, f);
    fread(&(liste.capacite), sizeof(int), 1, f);
    liste.comptes = (Compte *)malloc(liste.capacite * sizeof(Compte));
    fread(liste.comptes,sizeof(Compte),liste.capacite,f);

    fclose(f);
    return liste;
}

int main() {
    ListeComptes liste;
    liste.nombre = 0;
    liste.capacite = 4;
    liste.comptes = (Compte *)malloc(liste.capacite * sizeof(Compte));
    liste.comptes[0] = creer_compte(1, "Alice", 1000.0, "2024-01-01");
    liste.comptes[1] = creer_compte(2, "Bob", 1500.0, "2024-02-01");
    liste.comptes[2] = creer_compte(3, "Charlie", 2000.0, "2024-03-01");
    liste.comptes[3] = creer_compte(4, "Diana", 2500.0, "2024-04-01");

    liste.nombre = liste.capacite;
    sauvgarder_comptes("data/comptes.dat", &liste);

    ListeComptes liste_chargee = charger_comptes("data/comptes.dat");
    printf("%d comptes charges du fichier:\n", liste_chargee.capacite);
    for(int i = 0; i < liste_chargee.capacite; i++) {
        afficher_compte(&liste_chargee.comptes[i]);
    }
    
    return 0;
}