#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include"../include/compte.h"
#include"../include/fichier.h"
#include"../include/transaction.h"
#include"../include/queue.h"

void creer_transaction(Queue *q, int numero_compte, const char *type, double montant) {
    Transaction t;
    t.id = q->taille + 1;
    t.numero_compte = numero_compte;
    snprintf(t.type, sizeof(t.type), "%s", type);
    t.montant = montant;
    t.suiv = NULL;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    snprintf(t.date, sizeof(t.date), "%04d-%02d-%02d", 
             tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday);
    
    // Add to in-memory queue
    enfiler(q, &t);
    
    // Also save to disk file
    FILE *f = fopen("data/transactions.dat", "ab");
    if(f != NULL) {
        size_t written = fwrite(&t, sizeof(Transaction), 1, f);
        if(written != 1) {
            perror("Erreur lors de l'ecriture de la transaction sur disque");
        }
        fclose(f);
    } else {
        perror("Erreur lors de l'ouverture du fichier transactions.dat");
    }
}

void depot(ListeComptes *liste, Queue *q, int numero_compte, double montant) {
    for(int i = 0; i < liste->nombre; i++) {
        if(liste->comptes[i].numero == numero_compte) {
            liste->comptes[i].solde += montant;
            printf("Depot de %.2f effectue sur le compte %d. Nouveau solde: %.2f\n", montant, numero_compte, liste->comptes[i].solde);
            modifierCompte(&liste->comptes[i]);
            creer_transaction(q, numero_compte, "depot", montant);
            return;
        }
    }
    printf("Compte %d non trouve.\n", numero_compte);
}

void retrait(ListeComptes *liste, Queue *q, int numero_compte, double montant) {
    for(int i = 0; i < liste->nombre; i++) {
        if(liste->comptes[i].numero == numero_compte) {
            if(liste->comptes[i].solde >= montant) {
                liste->comptes[i].solde -= montant;
                modifierCompte(&liste->comptes[i]);
                printf("Retrait de %.2f effectue sur le compte %d. Nouveau solde: %.2f\n", montant, numero_compte, liste->comptes[i].solde);
                creer_transaction(q, numero_compte, "retrait", montant);
            } else {
                printf("Fonds insuffisants pour le retrait de %.2f sur le compte %d. Solde actuel: %.2f\n", montant, numero_compte, liste->comptes[i].solde);
            }
            return;
        }
    }
    printf("Compte %d non trouve.\n", numero_compte);
}

void realiser_virement(ListeComptes *liste, Queue *q, int numero_compte_source, int numero_compte_destination, double montant) {
    int trouve_source = 0, trouve_destination = 0;
    for(int i = 0; i < liste->nombre; i++) {
        if(liste->comptes[i].numero == numero_compte_source) {
            trouve_source = 1;
            if(liste->comptes[i].solde >= montant) {
                liste->comptes[i].solde -= montant;
                modifierCompte(&liste->comptes[i]);
            } else {
                printf("Fonds insuffisants pour le virement de %.2f du compte %d. Solde actuel: %.2f\n", montant, numero_compte_source, liste->comptes[i].solde);
                return;
            }
        }
        if(liste->comptes[i].numero == numero_compte_destination) {
            trouve_destination = 1;
            liste->comptes[i].solde += montant;
            modifierCompte(&liste->comptes[i]);
        }
    }
    if(!trouve_source) {
        printf("Compte source %d non trouve.\n", numero_compte_source);
    }
    if(!trouve_destination) {
        printf("Compte destination %d non trouve.\n", numero_compte_destination);
    }
    if(trouve_source && trouve_destination) {
        printf("Virement de %.2f effectue du compte %d au compte %d.\n", montant, numero_compte_source, numero_compte_destination);
        creer_transaction(q, numero_compte_source, "virement", montant);
    }
}

void afficher_historique_transactions(Queue *q, int numero_compte) {
    printf("=== Historique des transactions pour le compte %d ===\n", numero_compte);
    if(est_vide(q)) {
        printf("Aucune transaction.\n");
        return;
    }
    
    Transaction *current = q->tete;
    int count = 0;
    while(current != NULL) {
        if(current->numero_compte == numero_compte) {
            printf("ID: %d | Type: %s | Montant: %.2f EUR | Date: %s\n", 
                   current->id, current->type, current->montant, current->date);
            count++;
        }
        current = current->suiv;
    }
    
    if(count == 0) {
        printf("Aucune transaction pour ce compte.\n");
    }
    printf("\n");
}

