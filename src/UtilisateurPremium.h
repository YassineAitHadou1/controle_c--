#ifndef UTILISATEUR_PREMIUM_H
#define UTILISATEUR_PREMIUM_H

#include "Utilisateur.h"

class UtilisateurPremium : public Utilisateur {
private:
    int maxAmis;

public:
    UtilisateurPremium(const std::string& nom, int maxAmis);

    // Vrai si la limite d'amis n'est pas encore atteinte
    bool peutAjouterAmi() const override;

    // Ajouter un ami en verifiant la limite
    void ajouterAmiPremium(const std::string& ami);

    // += respecte aussi la limite
    UtilisateurPremium& operator+=(const std::string& ami) override;

    void afficher(std::ostream& os) const override;
    std::string versJson() const override;

    friend std::ostream& operator<<(std::ostream& os, const UtilisateurPremium& utilisateurPremium);
};

#endif
