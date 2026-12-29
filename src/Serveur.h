#ifndef SERVEUR_H
#define SERVEUR_H

#include "ReseauSocial.h"

// Lance le serveur web sur le port 8080 (bloque jusqu'a l'arret du programme).
// Retourne false si le serveur n'a pas pu demarrer.
bool demarrerServeur(ReseauSocial& reseau);

#endif
