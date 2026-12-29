#ifndef RESEAU_SOCIAL_H
#define RESEAU_SOCIAL_H

#include <string>
#include <vector>
#include "Utilisateur.h"
#include "UtilisateurPremium.h"

class ReseauSocial {
private:
    // Ces deux vecteurs sont notre "base de donnees" (en memoire)
    std::vector<Utilisateur> utilisateursStandards;
    std::vector<UtilisateurPremium> utilisateursPremium;

    // Reunit tous les utilisateurs dans un seul vecteur de la classe abstraite.
    // On utilise des pointeurs car un objet abstrait ne peut pas etre copie.
    std::vector<const Affichable*> tousLesUtilisateurs() const;

    // Retourne l'utilisateur, ou nullptr s'il n'existe pas
    Utilisateur* chercherUtilisateur(const std::string& nom);

public:
    // Creer un utilisateur a partir de son nom
    void ajouterUtilisateurStandard(const std::string& nom);
    void ajouterUtilisateurPremium(const std::string& nom, int maxAmis);

    // Ajouter un utilisateur deja cree (avec ses amis et ses publications)
    void ajouterUtilisateurStandard(const Utilisateur& utilisateur);
    void ajouterUtilisateurPremium(const UtilisateurPremium& utilisateur);

    void afficherUtilisateurs() const;

    // Methodes utilisees par le serveur web
    bool existe(const std::string& nom);
    std::string versJson() const;

    // Ces deux methodes retournent un message d'erreur, ou "" si tout va bien
    std::string ajouterAmi(const std::string& nom, const std::string& ami);
    std::string publier(const std::string& nom, const Publication& publication);
};

#endif
