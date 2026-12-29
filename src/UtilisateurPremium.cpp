#include "UtilisateurPremium.h"

UtilisateurPremium::UtilisateurPremium(const std::string& nom, int maxAmis)
    : Utilisateur(nom), maxAmis(maxAmis) {}

bool UtilisateurPremium::peutAjouterAmi() const {
    return getNombreAmis() < maxAmis;
}

void UtilisateurPremium::ajouterAmiPremium(const std::string& ami) {
    if (peutAjouterAmi()) {
        Utilisateur::operator+=(ami);   // on reutilise le += de la classe mere
    } else {
        std::cout << "Limite atteinte : " << getNom() << " ne peut pas ajouter "
                  << ami << " (max " << maxAmis << " amis)\n";
    }
}

UtilisateurPremium& UtilisateurPremium::operator+=(const std::string& ami) {
    ajouterAmiPremium(ami);
    return *this;
}

void UtilisateurPremium::afficher(std::ostream& os) const {
    os << "Utilisateur premium : " << getNom() << " (max " << maxAmis << " amis)\n";
    afficherDetails(os);
}

std::string UtilisateurPremium::versJson() const {
    return "{\"type\":\"premium\",\"maxAmis\":" + std::to_string(maxAmis) + "," + champsJson() + "}";
}

std::ostream& operator<<(std::ostream& os, const UtilisateurPremium& utilisateurPremium) {
    utilisateurPremium.afficher(os);
    return os;
}
