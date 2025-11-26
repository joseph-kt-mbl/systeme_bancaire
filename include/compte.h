#ifndef COMPTE_H
#define COMPTE_H
// compte.h
 typedef struct Compte {
 int numero;
 char titulaire[50];
 double solde;
 char date_creation[20];
} Compte;

typedef struct ListeComptes { 
 Compte *comptes;
 int nombre;
 int capacite;
 } ListeComptes;


Compte creer_compte(int numero, const char *titulaire, double solde, const char *date_creation);
void afficher_compte(const Compte *compte);
double consulterSolde(const Compte* c);
void modifierCompte(Compte* c);

#endif // COMPTE_H