#include "Publication.h"
#include "Json.h"

Publication::Publication(const std::string& contenu, const std::string& date)
    : contenu(contenu), date(date) {}

void Publication::afficher(std::ostream& os) const {
    os << "[" << date << "] " << contenu;
}

std::string Publication::versJson() const {
    return "{\"contenu\":" + texteJson(contenu) + ",\"date\":" + texteJson(date) + "}";
}

std::ostream& operator<<(std::ostream& os, const Publication& publication) {
    publication.afficher(os);
    return os;
}
