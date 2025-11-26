#include<stdio.h>
#include<stdlib.h>
#include"../include/fichier.h"
#include"../include/compte.h"
#include"../include/transaction.h"
#include<time.h>


void sauvgarder_comptes(const char * nom_fichier, const ListeComptes * liste){
    FILE *f = fopen(nom_fichier, "wb");
    if(f == NULL){
        perror("Erreur lors de l'ouverture du fichier pour ecriture");
        return;
    }
    fwrite(&(liste->nombre), sizeof(int), 1, f);
    fwrite(&(liste->capacite), sizeof(int), 1, f);
    fwrite(liste->comptes, sizeof(Compte), liste->capacite, f);
    fclose(f);
}
ListeComptes charger_comptes(const char *nom_fichier){
    FILE *f = fopen(nom_fichier, "rb");
    ListeComptes liste;
    fread(&(liste.nombre), sizeof(int), 1, f);
    fread(&(liste.capacite), sizeof(int), 1, f);
    liste.comptes = (Compte *)malloc(liste.capacite * sizeof(Compte));
    fread(liste.comptes,sizeof(Compte),liste.capacite,f);

    fclose(f);
    return liste;
}
void sauvgarder_transactions(const char *nom_fichier, const Transaction *tete){
    FILE *f = fopen(nom_fichier, "wb");
    if(f == NULL){
        perror("Erreur lors de l'ouverture du fichier pour ecriture");
        return;
    }
    const Transaction *current = tete;
    while(current != NULL){
        fwrite(current, sizeof(Transaction), 1, f);
        current = current->suiv;
    }
    fclose(f);
}

Queue charger_transactions(const char *nom_fichier){
    Queue q = creer_queue();
    FILE *f = fopen(nom_fichier, "rb");
    if(f == NULL){
        perror("Erreur lors de l'ouverture du fichier pour lecture");
        return q;
    }
    Transaction temp;
    while(fread(&temp, sizeof(Transaction), 1, f) == 1){
        enfiler(&q, &temp);
    }
    fclose(f);
    return q;
}
void ajouter_transaction(int numero_compte, const char *type, double montant){
    // This function is now mainly for direct disk appending if needed
    // Most transactions are saved via creer_transaction() in transaction.c
    
    Queue q = charger_transactions("data/transactions.dat");
    
    // Find the next ID
    int next_id = 1;
    if(!est_vide(&q)) {
        struct Transaction *current = q.tete;
        int max_id = current->id;
        while(current != NULL) {
            if(current->id > max_id) max_id = current->id;
            current = current->suiv;
        }
        next_id = max_id + 1;
    }
    
    // Create new transaction
    struct Transaction nouveau;
    nouveau.id = next_id;
    nouveau.numero_compte = numero_compte;
    snprintf(nouveau.type, sizeof(nouveau.type), "%s", type);
    nouveau.montant = montant;
    nouveau.suiv = NULL;
    
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    snprintf(nouveau.date, sizeof(nouveau.date), "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    
    // Append to file
    FILE *f = fopen("data/transactions.dat", "ab");
    if(f != NULL) {
        size_t written = fwrite(&nouveau, sizeof(struct Transaction), 1, f);
        if(written != 1) {
            perror("Erreur lors de l'ecriture de la transaction");
        }
        fclose(f);
    } else {
        perror("Erreur lors de l'ouverture du fichier pour ecriture");
    }
    
    // Cleanup
    liberer_queue(&q);
}