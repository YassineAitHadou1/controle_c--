#include "ReseauSocial.h"
#include "Serveur.h"

int main() {
    // 1. Creation d'utilisateurs standards
    Utilisateur ali("Ali");
    Utilisateur sara("Sara");
    Utilisateur youssef("Youssef");

    ali += "Sara";
    ali += "Youssef";
    ali += "Sara";      // deja ami : ignore
    sara += "Ali";

    // 2. Creation d'utilisateurs premium (avec une limite d'amis)
    UtilisateurPremium lina("Lina", 2);
    UtilisateurPremium omar("Omar", 5);

    lina.ajouterAmiPremium("Ali");
    lina.ajouterAmiPremium("Sara");
    lina.ajouterAmiPremium("Omar");   // refuse : limite de 2 amis atteinte
    omar += "Lina";

    // 3. Creation de publications
    Publication p1("Bonjour tout le monde !", "2026-12-10");
    Publication p2("J'apprends le C++", "2026-12-11");
    Publication p3("Je suis premium", "2026-12-12");

    ali.ajouterPublication(p1);
    sara.ajouterPublication(p2);
    lina.ajouterPublication(p3);

    // 4. Ajout des utilisateurs au reseau social
    ReseauSocial reseau;
    reseau.ajouterUtilisateurStandard(ali);
    reseau.ajouterUtilisateurStandard(sara);
    reseau.ajouterUtilisateurStandard(youssef);
    reseau.ajouterUtilisateurPremium(lina);
    reseau.ajouterUtilisateurPremium(omar);

    // 5. Affichage des details dans la console
    std::cout << "\n===== Reseau social =====\n\n";
    reseau.afficherUtilisateurs();

    // 6. Affichage dans le navigateur
    if (!demarrerServeur(reseau)) {
        std::cout << "Erreur : le port 8080 est deja utilise" << std::endl;
        return 1;
    }
    return 0;
}
