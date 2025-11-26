#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/compte.h"
#include "../include/fichier.h"
#include "../include/transaction.h"
#include "../include/queue.h"

// ============= RECURSIVE FUNCTIONS =============

// Recursive: Count transactions for a specific account
int compter_transactions_compte_recursif(struct Transaction *t, int numero_compte) {
    if (t == NULL) {
        return 0;
    }
    int count = (t->numero_compte == numero_compte) ? 1 : 0;
    return count + compter_transactions_compte_recursif(t->suiv, numero_compte);
}

// Recursive: Sum transaction amounts for a specific account
double somme_transactions_compte_recursif(struct Transaction *t, int numero_compte) {
    if (t == NULL) {
        return 0.0;
    }
    double montant = (t->numero_compte == numero_compte) ? t->montant : 0.0;
    return montant + somme_transactions_compte_recursif(t->suiv, numero_compte);
}

// Recursive: Find max transaction amount for a specific account
double max_transaction_compte_recursif(struct Transaction *t, int numero_compte, double current_max) {
    if (t == NULL) {
        return current_max;
    }
    double max = current_max;
    if (t->numero_compte == numero_compte && t->montant > max) {
        max = t->montant;
    }
    return max_transaction_compte_recursif(t->suiv, numero_compte, max);
}

// ============= ITERATIVE FUNCTIONS =============

// Iterative: Count transactions for a specific account
int compter_transactions_compte_iteratif(struct Transaction *t, int numero_compte) {
    int count = 0;
    struct Transaction *current = t;
    while (current != NULL) {
        if (current->numero_compte == numero_compte) {
            count++;
        }
        current = current->suiv;
    }
    return count;
}

// Iterative: Sum transaction amounts for a specific account
double somme_transactions_compte_iteratif(struct Transaction *t, int numero_compte) {
    double sum = 0.0;
    struct Transaction *current = t;
    while (current != NULL) {
        if (current->numero_compte == numero_compte) {
            sum += current->montant;
        }
        current = current->suiv;
    }
    return sum;
}

// Iterative: Find max transaction amount for a specific account
double max_transaction_compte_iteratif(struct Transaction *t, int numero_compte) {
    double max = 0.0;
    struct Transaction *current = t;
    while (current != NULL) {
        if (current->numero_compte == numero_compte && current->montant > max) {
            max = current->montant;
        }
        current = current->suiv;
    }
    return max;
}

int main() {
    printf("========== ANALYSE DE PERFORMANCE ==========\n\n");

    // Load accounts
    ListeComptes liste = charger_comptes("data/comptes.dat");
    
    if (liste.nombre == 0) {
        printf("Aucun compte trouve.\n");
        return 1;
    }
    
    printf("Comptes charges: %d\n\n", liste.nombre);

    // Load transactions into queue
    Queue queue_transactions = charger_transactions("data/transactions.dat");
    printf("Transactions chargees: %d\n\n", taille_queue(&queue_transactions));

    if (est_vide(&queue_transactions)) {
        printf("Aucune transaction trouvee.\n");
        return 1;
    }

    // ============= PERFORMANCE TEST =============
    printf("========== COMPARAISON RECURSIF vs ITERATIF ==========\n\n");

    for (int i = 0; i < liste.nombre; i++) {
        int numero = liste.comptes[i].numero;
        
        printf("--- Compte %d (%s) ---\n", numero, liste.comptes[i].titulaire);

        // TEST 1: COUNT TRANSACTIONS
        printf("\n1. COMPTAGE DES TRANSACTIONS:\n");
        
        clock_t start = clock();
        int count_rec = compter_transactions_compte_recursif(queue_transactions.tete, numero);
        clock_t end = clock();
        double time_rec = (double)(end - start) / CLOCKS_PER_SEC * 1000000; // en microsecondes
        
        start = clock();
        int count_iter = compter_transactions_compte_iteratif(queue_transactions.tete, numero);
        end = clock();
        double time_iter = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
        
        printf("   Recursif:  %d transactions | Temps: %.2f µs\n", count_rec, time_rec);
        printf("   Iteratif:  %d transactions | Temps: %.2f µs\n", count_iter, time_iter);
        
        if (time_rec != 0 || time_iter != 0) {
            double speedup = time_rec / (time_iter > 0 ? time_iter : 1);
            if (speedup > 1) {
                printf("   → Iteratif est %.2fx plus rapide\n", speedup);
            } else if (speedup < 1) {
                printf("   → Recursif est %.2fx plus rapide\n", 1/speedup);
            } else {
                printf("   → Temps similaire\n");
            }
        }

        // TEST 2: SUM AMOUNTS
        printf("\n2. SOMME DES MONTANTS:\n");
        
        start = clock();
        double sum_rec = somme_transactions_compte_recursif(queue_transactions.tete, numero);
        end = clock();
        time_rec = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
        
        start = clock();
        double sum_iter = somme_transactions_compte_iteratif(queue_transactions.tete, numero);
        end = clock();
        time_iter = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
        
        printf("   Recursif:  %.2f EUR | Temps: %.2f µs\n", sum_rec, time_rec);
        printf("   Iteratif:  %.2f EUR | Temps: %.2f µs\n", sum_iter, time_iter);
        
        if (time_rec != 0 || time_iter != 0) {
            double speedup = time_rec / (time_iter > 0 ? time_iter : 1);
            if (speedup > 1) {
                printf("   → Iteratif est %.2fx plus rapide\n", speedup);
            } else if (speedup < 1) {
                printf("   → Recursif est %.2fx plus rapide\n", 1/speedup);
            } else {
                printf("   → Temps similaire\n");
            }
        }

        // TEST 3: MAX AMOUNT
        printf("\n3. MONTANT MAXIMUM:\n");
        
        start = clock();
        double max_rec = max_transaction_compte_recursif(queue_transactions.tete, numero, 0.0);
        end = clock();
        time_rec = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
        
        start = clock();
        double max_iter = max_transaction_compte_iteratif(queue_transactions.tete, numero);
        end = clock();
        time_iter = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
        
        printf("   Recursif:  %.2f EUR | Temps: %.2f µs\n", max_rec, time_rec);
        printf("   Iteratif:  %.2f EUR | Temps: %.2f µs\n", max_iter, time_iter);
        
        if (time_rec != 0 || time_iter != 0) {
            double speedup = time_rec / (time_iter > 0 ? time_iter : 1);
            if (speedup > 1) {
                printf("   → Iteratif est %.2fx plus rapide\n", speedup);
            } else if (speedup < 1) {
                printf("   → Recursif est %.2fx plus rapide\n", 1/speedup);
            } else {
                printf("   → Temps similaire\n");
            }
        }
        
        printf("\n");
    }

    // ============= GLOBAL STATISTICS =============
    printf("========== STATISTIQUES GLOBALES ==========\n\n");
    
    printf("Total des comptes: %d\n", liste.nombre);
    printf("Total des transactions: %d\n", taille_queue(&queue_transactions));
    
    double total_soldes = 0.0;
    for (int i = 0; i < liste.nombre; i++) {
        total_soldes += liste.comptes[i].solde;
    }
    printf("Total des soldes: %.2f EUR\n", total_soldes);

    // Cleanup
    printf("\n--- Nettoyage memoire ---\n");
    free(liste.comptes);
    liberer_queue(&queue_transactions);
    printf("Memoire liberee\n");

    printf("\n========== FIN DE L'ANALYSE ==========\n");
    return 0;
}