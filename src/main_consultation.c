#include<stdio.h>
#include<stdlib.h>
#include"../include/compte.h"
#include"../include/fichier.h"
#include"../include/transaction.h"
#include"../include/queue.h"

// Recursive function to calculate total of all transactions
double calculer_total_transactions_recursif(struct Transaction *t) {
    if (t == NULL) {
        return 0.0;
    }
    return t->montant + calculer_total_transactions_recursif(t->suiv);
}

// Recursive function to count transactions
int compter_transactions_recursif(struct Transaction *t) {
    if (t == NULL) {
        return 0;
    }
    return 1 + compter_transactions_recursif(t->suiv);
}

// Recursive function to calculate total for a specific account
double calculer_total_compte_recursif(struct Transaction *t, int numero_compte) {
    if (t == NULL) {
        return 0.0;
    }
    double montant = (t->numero_compte == numero_compte) ? t->montant : 0.0;
    return montant + calculer_total_compte_recursif(t->suiv, numero_compte);
}

int main() {
    printf("========== CONSULTATION BANCAIRE ==========\n\n");

    // Load accounts from file
    printf("--- Chargement des comptes ---\n");
    ListeComptes liste = charger_comptes("data/comptes.dat");
    
    if (liste.nombre == 0) {
        printf("Aucun compte trouve dans le fichier.\n");
        return 1;
    }
    
    printf("%d comptes charges avec succes.\n\n", liste.nombre);

    // Load transactions from file into queue
    Queue queue_transactions = charger_transactions("data/transactions.dat");

    // 1. CONSULTATION DES SOLDES
    printf("--- 1. Consultation des Soldes ---\n");
    for (int i = 0; i < liste.nombre; i++) {
        double solde = consulterSolde(&liste.comptes[i]);
        printf("Compte %d (%s): Solde = %.2f EUR\n",
               liste.comptes[i].numero,
               liste.comptes[i].titulaire,
               solde);
    }

    double total_soldes = 0.0;
    for (int i = 0; i < liste.nombre; i++) {
        total_soldes += liste.comptes[i].solde;
    }
    printf("\nTotal des soldes de tous les comptes: %.2f EUR\n", total_soldes);

    // 2. AFFICHAGE DE L'HISTORIQUE DES TRANSACTIONS
    printf("\n--- 2. Historique des Transactions ---\n");
    afficher_queue(&queue_transactions);

    // Display transaction history for each account
    printf("\n--- Historique par compte ---\n");
    for (int i = 0; i < liste.nombre; i++) {
        afficher_historique_transactions(&queue_transactions, liste.comptes[i].numero);
    }

    // 3. CALCULS RECURSIFS DES TOTAUX
    printf("\n--- 3. Calculs Recursifs des Totaux ---\n");
    
    // Total de toutes les transactions
    double total_all = calculer_total_transactions_recursif(queue_transactions.tete);
    int count_all = compter_transactions_recursif(queue_transactions.tete);
    
    printf("Total de toutes les transactions: %.2f EUR\n", total_all);
    printf("Nombre total de transactions: %d\n", count_all);
    
    if (count_all > 0) {
        printf("Montant moyen par transaction: %.2f EUR\n", total_all / count_all);
    }

    // Per-account recursive calculations
    printf("\n--- Totaux par compte (calcul recursif) ---\n");
    for (int i = 0; i < liste.nombre; i++) {
        double total_compte = calculer_total_compte_recursif(queue_transactions.tete, 
                                                             liste.comptes[i].numero);
        printf("Compte %d (%s): Total transactions = %.2f EUR\n",
               liste.comptes[i].numero,
               liste.comptes[i].titulaire,
               total_compte);
    }

    // 4. STATISTIQUES SUPPLEMENTAIRES
    printf("\n--- 4. Statistiques Supplementaires ---\n");
    double moyenne_solde = 0.0;
    double min_solde = liste.comptes[0].solde;
    double max_solde = liste.comptes[0].solde;
    
    for (int i = 0; i < liste.nombre; i++) {
        double solde = liste.comptes[i].solde;
        moyenne_solde += solde;
        if (solde < min_solde) min_solde = solde;
        if (solde > max_solde) max_solde = solde;
    }
    
    moyenne_solde /= liste.nombre;
    
    printf("Solde moyen: %.2f EUR\n", moyenne_solde);
    printf("Solde minimum: %.2f EUR\n", min_solde);
    printf("Solde maximum: %.2f EUR\n", max_solde);
    printf("Nombre total de comptes: %d\n", liste.nombre);
    printf("Nombre total de transactions: %d\n", taille_queue(&queue_transactions));

    // Cleanup
    printf("\n--- Nettoyage memoire ---\n");
    free(liste.comptes);
    liberer_queue(&queue_transactions);
    printf("Memoire liberee\n");
    printf("\n========== FIN DE LA CONSULTATION ==========\n");
    
    return 0;
}