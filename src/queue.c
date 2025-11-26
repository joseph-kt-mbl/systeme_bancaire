#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/queue.h"
#include "../include/transaction.h"

// Initialize an empty queue
Queue creer_queue() {
    Queue q;
    q.tete = NULL;
    q.queue = NULL;
    q.taille = 0;
    return q;
}

// Check if queue is empty
int est_vide(Queue *q) {
    return q->taille == 0;
}

// Add transaction to the end of queue (enqueue)
void enfiler(Queue *q, Transaction *transaction) {
    Transaction *nouveau = (Transaction *)malloc(sizeof(Transaction));
    *nouveau = *transaction;
    nouveau->suiv = NULL;
    
    if(est_vide(q)) {
        q->tete = nouveau;
        q->queue = nouveau;
    } else {
        q->queue->suiv = nouveau;
        q->queue = nouveau;
    }
    q->taille++;
}

// Remove transaction from the beginning of queue (dequeue)
Transaction* defiler(Queue *q) {
    if(est_vide(q)) {
        return NULL;
    }
    
    Transaction *temp = q->tete;
    q->tete = q->tete->suiv;
    q->taille--;
    
    if(est_vide(q)) {
        q->queue = NULL;
    }
    
    return temp;
}

// Get the first transaction without removing it
Transaction* premier(Queue *q) {
    if(est_vide(q)) {
        return NULL;
    }
    return q->tete;
}

// Get queue size
int taille_queue(Queue *q) {
    return q->taille;
}

// Display all transactions in queue
void afficher_queue(Queue *q) {
    if(est_vide(q)) {
        printf("Queue vide.\n");
        return;
    }
    
    printf("=== Contenu de la Queue ===\n");
    Transaction *current = q->tete;
    while(current != NULL) {
        printf("ID: %d | Compte: %d | Type: %s | Montant: %.2f EUR | Date: %s\n",
               current->id, current->numero_compte, current->type, 
               current->montant, current->date);
        current = current->suiv;
    }
    printf("Taille: %d\n\n", q->taille);
}

// Free all transactions in queue
void liberer_queue(Queue *q) {
    while(!est_vide(q)) {
        Transaction *temp = defiler(q);
        free(temp);
    }
}
