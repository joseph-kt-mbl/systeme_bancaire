#include<stdio.h>
#include<stdlib.h>
#include"../include/compte.h"
#include"../include/fichier.h"
#include"../include/transaction.h"

int main(){
    ListeComptes liste;
    liste = charger_comptes("data/comptes.dat");
    // retrait(&liste, 1, 700.0);
    // sauvgarder_comptes("data/comptes.dat", &liste);
    afficher_compte(&liste.comptes[0]);
    afficher_compte(&liste.comptes[1]);

    return 0;
}