#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/compte.h"
#include "../include/fichier.h"
#include "../include/transaction.h"
#include "../include/queue.h"

int main() {
    printf("========== SYSTEME BANCAIRE ==========\n\n");

    // Initialize transaction queue
    Queue queue_transactions = creer_queue();

    // 1. CREATE ACCOUNTS (creer_compte)
    printf("--- 1. Creation des comptes ---\n");
    ListeComptes liste;
    liste.nombre = 5;
    liste.capacite = 10;
    liste.comptes = (Compte *)malloc(liste.capacite * sizeof(Compte));
    
    liste.comptes[0] = creer_compte(1001, "Alice Martin", 5000.0, "2023-01-15");
    liste.comptes[1] = creer_compte(1002, "Bob Dupont", 3500.0, "2023-02-20");
    liste.comptes[2] = creer_compte(1003, "Charlie Bernard", 7200.0, "2023-03-10");
    liste.comptes[3] = creer_compte(1004, "Diana Laurent", 2000.0, "2023-04-05");
    liste.comptes[4] = creer_compte(1005, "Eve Richard", 4800.0, "2023-05-12");
    
    for(int i = 0; i < liste.nombre; i++) {
        afficher_compte(&liste.comptes[i]);
    }

    // 2. CONSULT BALANCE (consulterSolde)
    printf("\n--- 2. Consultation des soldes ---\n");
    for(int i = 0; i < liste.nombre; i++) {
        double solde = consulterSolde(&liste.comptes[i]);
        printf("Compte %d (%s): Solde = %.2f EUR\n", 
               liste.comptes[i].numero, 
               liste.comptes[i].titulaire, 
               solde);
    }

    // 3. DEPOSIT (depot)
    printf("\n--- 3. Depots sur les comptes ---\n");
    depot(&liste, &queue_transactions, 1001, 1500.0);
    depot(&liste, &queue_transactions, 1003, 500.0);
    depot(&liste, &queue_transactions, 1005, 2000.0);

    // 4. WITHDRAWAL (retrait)
    printf("\n--- 4. Retraits sur les comptes ---\n");
    retrait(&liste, &queue_transactions, 1002, 500.0);
    retrait(&liste, &queue_transactions, 1004, 300.0);
    retrait(&liste, &queue_transactions, 1001, 10000.0);  // Insufficient funds test

    // 5. TRANSFER (realiser_virement)
    printf("\n--- 5. Virements entre comptes ---\n");
    realiser_virement(&liste, &queue_transactions, 1001, 1002, 2000.0);
    realiser_virement(&liste, &queue_transactions, 1003, 1004, 1500.0);
    realiser_virement(&liste, &queue_transactions, 1005, 1001, 1000.0);
    realiser_virement(&liste, &queue_transactions, 1002, 1099, 500.0);  // Invalid destination test

    // 6. MODIFY ACCOUNT (modifierCompte)
    printf("\n--- 6. Modification d'un compte ---\n");
    printf("Avant modification:\n");
    afficher_compte(&liste.comptes[0]);
    
    strcpy(liste.comptes[0].titulaire, "Alice Martin-Smith");
    liste.comptes[0].solde += 100.0;
    modifierCompte(&liste.comptes[0]);
    
    printf("Apres modification:\n");
    afficher_compte(&liste.comptes[0]);

    // 7. DISPLAY ACCOUNT (afficher_compte)
    printf("\n--- 7. Affichage des comptes finaux ---\n");
    for(int i = 0; i < liste.nombre; i++) {
        afficher_compte(&liste.comptes[i]);
    }

    // 8. SAVE ACCOUNTS (sauvgarder_comptes)
    printf("\n--- 8. Sauvegarde des comptes ---\n");
    sauvgarder_comptes("data/comptes.dat", &liste);
    printf("Comptes sauvegrardes dans 'data/comptes.dat'\n");

    // 9. LOAD ACCOUNTS (charger_comptes)
    printf("\n--- 9. Chargement des comptes ---\n");
    ListeComptes liste_chargee = charger_comptes("data/comptes.dat");
    printf("%d comptes charges du fichier:\n", liste_chargee.nombre);
    for(int i = 0; i < liste_chargee.nombre; i++) {
        printf("  Compte %d: %s, Solde: %.2f EUR\n", 
               liste_chargee.comptes[i].numero,
               liste_chargee.comptes[i].titulaire,
               liste_chargee.comptes[i].solde);
    }

    // 10. TRANSACTION HISTORY (afficher_historique_transactions with Queue)
    printf("\n--- 10. Historique des transactions (Queue) ---\n");
    afficher_historique_transactions(&queue_transactions, 1001);
    afficher_historique_transactions(&queue_transactions, 1002);
    afficher_historique_transactions(&queue_transactions, 1003);

    // 11. DISPLAY ENTIRE QUEUE
    printf("\n--- 11. Affichage complet de la Queue ---\n");
    afficher_queue(&queue_transactions);

    // Cleanup
    printf("--- Nettoyage memoire ---\n");
    free(liste.comptes);
    free(liste_chargee.comptes);
    liberer_queue(&queue_transactions);
    printf("Memoire liberee\n");

    printf("\n========== FIN DU PROGRAMME ==========\n");
    return 0;
}
