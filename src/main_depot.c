#include<stdio.h>
#include<stdlib.h>
#include"../include/compte.h"
#include"../include/fichier.h"
#include"../include/transaction.h"

int main(){
    ListeComptes liste;
    liste = charger_comptes("data/comptes.dat");
    Queue queue_transactions = charger_transactions("data/transactions.dat");
    depot(&liste, &queue_transactions, 1, 700.0);
    sauvgarder_comptes("data/comptes.dat", &liste);
    afficher_compte(&liste.comptes[0]);
    return 0;
}