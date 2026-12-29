#ifndef PUBLICATION_H
#define PUBLICATION_H

#include "Affichable.h"

class Publication : public Affichable {
private:
    std::string contenu;
    std::string date;

public:
    Publication(const std::string& contenu, const std::string& date);

    void afficher(std::ostream& os) const override;
    std::string versJson() const override;

    friend std::ostream& operator<<(std::ostream& os, const Publication& publication);
};

#endif
