#include "../lib/httplib.h"   // bibliotheque qui gere le protocole HTTP
#include "Serveur.h"

#include <cstdlib>
#include <mutex>

// Envoie la reponse : "" veut dire succes, sinon c'est un message d'erreur
void repondre(httplib::Response& reponse, const std::string& erreur) {
    if (erreur.empty()) {
        reponse.set_content("OK", "text/plain; charset=utf-8");
    } else {
        reponse.status = 400;
        reponse.set_content(erreur, "text/plain; charset=utf-8");
    }
}

bool demarrerServeur(ReseauSocial& reseau) {
    httplib::Server serveur;

    // Le serveur traite plusieurs requetes en meme temps.
    // Le verrou evite que deux requetes modifient les vecteurs au meme moment.
    std::mutex verrou;

    // Les pages HTML, CSS et JS sont dans le dossier "web"
    serveur.set_mount_point("/", "./web");

    // Lire tous les utilisateurs
    serveur.Get("/api/utilisateurs", [&](const httplib::Request&, httplib::Response& reponse) {
        std::lock_guard<std::mutex> garde(verrou);
        reponse.set_content(reseau.versJson(), "application/json");
    });

    // Creer un utilisateur
    serveur.Post("/api/utilisateurs", [&](const httplib::Request& requete, httplib::Response& reponse) {
        std::lock_guard<std::mutex> garde(verrou);
        std::string nom = requete.get_param_value("nom");
        std::string type = requete.get_param_value("type");
        int maxAmis = std::atoi(requete.get_param_value("maxAmis").c_str());

        if (nom.empty()) {
            repondre(reponse, "Le nom est obligatoire");
        } else if (reseau.existe(nom)) {
            repondre(reponse, "Ce nom existe déjà");
        } else if (type == "premium" && maxAmis < 1) {
            repondre(reponse, "La limite d'amis doit être au moins 1");
        } else if (type == "premium") {
            reseau.ajouterUtilisateurPremium(nom, maxAmis);
            repondre(reponse, "");
        } else {
            reseau.ajouterUtilisateurStandard(nom);
            repondre(reponse, "");
        }
    });

    // Ajouter un ami
    serveur.Post("/api/amis", [&](const httplib::Request& requete, httplib::Response& reponse) {
        std::lock_guard<std::mutex> garde(verrou);
        std::string nom = requete.get_param_value("nom");
        std::string ami = requete.get_param_value("ami");

        repondre(reponse, reseau.ajouterAmi(nom, ami));
    });

    // Ajouter une publication
    serveur.Post("/api/publications", [&](const httplib::Request& requete, httplib::Response& reponse) {
        std::lock_guard<std::mutex> garde(verrou);
        std::string nom = requete.get_param_value("nom");
        std::string contenu = requete.get_param_value("contenu");
        std::string date = requete.get_param_value("date");

        if (contenu.empty() || date.empty()) {
            repondre(reponse, "Le contenu et la date sont obligatoires");
        } else {
            repondre(reponse, reseau.publier(nom, Publication(contenu, date)));
        }
    });

    std::cout << "Serveur pret : http://localhost:8080" << std::endl;
    return serveur.listen("0.0.0.0", 8080);
}
