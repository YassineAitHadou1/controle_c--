#include "Utilisateur.h"
#include "Json.h"

Utilisateur::Utilisateur(const std::string& nom) : nom(nom) {}

Utilisateur& Utilisateur::operator+=(const std::string& ami) {
    if (!estAmiAvec(ami)) {
        amis.push_back(ami);
    }
    return *this;
}

bool Utilisateur::peutAjouterAmi() const {
    return true;
}

void Utilisateur::ajouterPublication(const Publication& publication) {
    publications.push_back(publication);
}

const std::string& Utilisateur::getNom() const {
    return nom;
}

int Utilisateur::getNombreAmis() const {
    return amis.size();
}

bool Utilisateur::estAmiAvec(const std::string& ami) const {
    for (const std::string& a : amis) {
        if (a == ami) {
            return true;
        }
    }
    return false;
}

void Utilisateur::afficherDetails(std::ostream& os) const {
    os << "  Amis (" << amis.size() << ") :";
    for (const std::string& ami : amis) {
        os << " " << ami;
    }
    os << "\n";

    os << "  Publications (" << publications.size() << ") :\n";
    for (const Publication& publication : publications) {
        os << "    - " << publication << "\n";
    }
}

void Utilisateur::afficher(std::ostream& os) const {
    os << "Utilisateur standard : " << nom << "\n";
    afficherDetails(os);
}

std::string Utilisateur::champsJson() const {
    std::string json = "\"nom\":" + texteJson(nom);

    json += ",\"amis\":[";
    for (size_t i = 0; i < amis.size(); i++) {
        if (i > 0) json += ",";
        json += texteJson(amis[i]);
    }

    json += "],\"publications\":[";
    for (size_t i = 0; i < publications.size(); i++) {
        if (i > 0) json += ",";
        json += publications[i].versJson();
    }

    return json + "]";
}

std::string Utilisateur::versJson() const {
    return "{\"type\":\"standard\"," + champsJson() + "}";
}

std::ostream& operator<<(std::ostream& os, const Utilisateur& utilisateur) {
    utilisateur.afficher(os);
    return os;
}
