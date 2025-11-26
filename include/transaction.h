#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "compte.h"
#include "queue.h"

typedef struct Transaction {
 int id;
 int numero_compte;
 char type[20]; // "depot", "retrait", "virement"CFLAGS = -Wall -Wextra -Wno-format-truncation -Iinclude
 double montant;
 char date[20];
 struct Transaction *suiv;
} Transaction;
void depot(ListeComptes *liste, Queue *q, int numero_compte, double montant);
void retrait(ListeComptes *liste, Queue *q, int numero_compte, double montant);
void realiser_virement(ListeComptes *liste, Queue *q, int numero_compte_source, int numero_compte_destination, double montant);
void afficher_historique_transactions(Queue *q, int numero_compte);

#endif // TRANSACTION_H