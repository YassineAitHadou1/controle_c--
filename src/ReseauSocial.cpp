#include "ReseauSocial.h"

std::vector<const Affichable*> ReseauSocial::tousLesUtilisateurs() const {
    std::vector<const Affichable*> tous;

    for (const Utilisateur& u : utilisateursStandards) {
        tous.push_back(&u);
    }
    for (const UtilisateurPremium& u : utilisateursPremium) {
        tous.push_back(&u);
    }
    return tous;
}

Utilisateur* ReseauSocial::chercherUtilisateur(const std::string& nom) {
    for (Utilisateur& u : utilisateursStandards) {
        if (u.getNom() == nom) return &u;
    }
    for (UtilisateurPremium& u : utilisateursPremium) {
        if (u.getNom() == nom) return &u;
    }
    return nullptr;
}

bool ReseauSocial::existe(const std::string& nom) {
    return chercherUtilisateur(nom) != nullptr;
}

void ReseauSocial::ajouterUtilisateurStandard(const std::string& nom) {
    ajouterUtilisateurStandard(Utilisateur(nom));
}

void ReseauSocial::ajouterUtilisateurPremium(const std::string& nom, int maxAmis) {
    ajouterUtilisateurPremium(UtilisateurPremium(nom, maxAmis));
}

void ReseauSocial::ajouterUtilisateurStandard(const Utilisateur& utilisateur) {
    // Le nom identifie l'utilisateur : il doit etre unique
    if (!existe(utilisateur.getNom())) {
        utilisateursStandards.push_back(utilisateur);
    }
}

void ReseauSocial::ajouterUtilisateurPremium(const UtilisateurPremium& utilisateur) {
    if (!existe(utilisateur.getNom())) {
        utilisateursPremium.push_back(utilisateur);
    }
}

void ReseauSocial::afficherUtilisateurs() const {
    // Polymorphisme : la bonne methode afficher() est choisie automatiquement
    for (const Affichable* utilisateur : tousLesUtilisateurs()) {
        utilisateur->afficher(std::cout);
        std::cout << "\n";
    }
}

std::string ReseauSocial::versJson() const {
    std::string json = "[";
    for (const Affichable* utilisateur : tousLesUtilisateurs()) {
        if (json != "[") json += ",";
        json += utilisateur->versJson();
    }
    return json + "]";
}

std::string ReseauSocial::ajouterAmi(const std::string& nom, const std::string& ami) {
    Utilisateur* utilisateur = chercherUtilisateur(nom);

    if (utilisateur == nullptr || !existe(ami)) return "Utilisateur introuvable";
    if (nom == ami) return "On ne peut pas s'ajouter soi-même";
    if (utilisateur->estAmiAvec(ami)) return "Cet ami est déjà dans la liste";
    if (!utilisateur->peutAjouterAmi()) return "Limite d'amis atteinte";

    *utilisateur += ami;
    return "";
}

std::string ReseauSocial::publier(const std::string& nom, const Publication& publication) {
    Utilisateur* utilisateur = chercherUtilisateur(nom);

    if (utilisateur == nullptr) return "Utilisateur introuvable";

    utilisateur->ajouterPublication(publication);
    return "";
}
