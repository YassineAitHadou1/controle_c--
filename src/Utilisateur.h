#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <string>
#include <vector>
#include "Affichable.h"
#include "Publication.h"

class Utilisateur : public Affichable {
private:
    std::string nom;
    std::vector<std::string> amis;
    std::vector<Publication> publications;

protected:
    // Parties communes, reutilisees par UtilisateurPremium
    void afficherDetails(std::ostream& os) const;
    std::string champsJson() const;

public:
    Utilisateur(const std::string& nom);

    // Ajouter un ami (sans duplication)
    virtual Utilisateur& operator+=(const std::string& ami);

    // Un utilisateur standard n'a pas de limite : toujours vrai
    virtual bool peutAjouterAmi() const;

    void ajouterPublication(const Publication& publication);

    const std::string& getNom() const;
    int getNombreAmis() const;
    bool estAmiAvec(const std::string& ami) const;

    void afficher(std::ostream& os) const override;
    std::string versJson() const override;

    friend std::ostream& operator<<(std::ostream& os, const Utilisateur& utilisateur);
};

#endif
