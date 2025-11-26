#ifndef QUEUE_H
#define QUEUE_H

/* Forward declaration tCC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRCS = src/main.c src/compte.c src/fichier.c src/transaction.c src/queue.c
OBJS = $(SRCS:.c=.o)
BIN = bin/prog.exe

all: $(BIN)

$(BIN): $(OBJS)
    $(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
    $(CC) $(CFLAGS) -c $< -o $@

clean:
    rm -f $(OBJS) $(BIN)

run: $(BIN)
    ./$(BIN)o avoid circular include with transaction.h */
struct Transaction;

typedef struct Queue {
    struct Transaction *tete;
    struct Transaction *queue;
    int taille;
} Queue;

// Initialize an empty queue
Queue creer_queue();

// Check if queue is empty
int est_vide(Queue *q);

// Add transaction to the end of queue (enqueue)
void enfiler(Queue *q, struct Transaction *transaction);

// Remove transaction from the beginning of queue (dequeue)
struct Transaction* defiler(Queue *q);

// Get the first transaction without removing it
struct Transaction* premier(Queue *q);

// Get queue size
int taille_queue(Queue *q);

// Display all transactions in queue
void afficher_queue(Queue *q);

// Free all transactions in queue
void liberer_queue(Queue *q);

#endif // QUEUE_H
