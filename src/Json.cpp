#include "Json.h"

std::string texteJson(const std::string& texte) {
    std::string resultat = "\"";

    for (char c : texte) {
        if (c == '"') {
            resultat += "\\\"";
        } else if (c == '\\') {
            resultat += "\\\\";
        } else if (c == '\n') {
            resultat += "\\n";
        } else if (c >= 0 && c < 32) {
            resultat += ' ';   // autres caracteres speciaux interdits en JSON
        } else {
            resultat += c;
        }
    }

    return resultat + "\"";
}
