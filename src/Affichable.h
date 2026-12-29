#ifndef AFFICHABLE_H
#define AFFICHABLE_H

#include <iostream>
#include <string>

// Classe ABSTRAITE : on ne peut pas creer d'objet "Affichable".
// Les classes derivees sont obligees d'ecrire les deux methodes "= 0".
class Affichable {
public:
    virtual ~Affichable() {}

    // Affichage dans la console
    virtual void afficher(std::ostream& os) const = 0;

    // Conversion en texte JSON pour les pages web
    virtual std::string versJson() const = 0;
};

#endif
