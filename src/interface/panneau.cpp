#include "panneau.hpp"

#include <cmath>
#include <sstream>

namespace projet::interface {

PanneauAide CreerPanneauAccueil() {
    return {{1.855F, 1.65F, 0.12F}, 0.9F, 0.55F, 2.5F,
            {"Bienvenue dans la chambre", "Pointez au sol pour vous deplacer.",
             "Saisissez un objet pour le deplacer.", "Relachez pour le poser."}};
}

std::string TexteDuPanneau(const PanneauAide &panneau) {
    std::ostringstream texte;
    for (std::size_t i = 0; i < panneau.lignes.size(); ++i) {
        if (i != 0) texte << '\n';
        texte << panneau.lignes[i];
    }
    return texte.str();
}

bool EstLisibleDepuis(const PanneauAide &panneau,
                      projet::interaction::Vec3 positionTete) noexcept {
    const float dx = panneau.position.x - positionTete.x;
    const float dy = panneau.position.y - positionTete.y;
    const float dz = panneau.position.z - positionTete.z;
    const float distanceCarree = dx * dx + dy * dy + dz * dz;
    return distanceCarree <= panneau.distanceLisible * panneau.distanceLisible;
}

}
