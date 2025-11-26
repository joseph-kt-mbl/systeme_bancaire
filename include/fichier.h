#ifndef FICHIER_H
#define FICHIER_H

#include "compte.h"
#include "transaction.h"


void sauvgarder_comptes(const char *nom_fichier,const ListeComptes *liste);
ListeComptes charger_comptes(const char *nom_fichier);
void sauvgarder_transactions(const char *nom_fichier, const Transaction *tete);
Queue charger_transactions(const char *nom_fichier);
void ajouter_transaction(int numero_compte, const char *type, double montant);
#endif