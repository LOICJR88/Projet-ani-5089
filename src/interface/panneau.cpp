#include "panneau.hpp"

#include <cmath>
namespace projet::panneau {

PanneauAide CreerPanneauAccueil() {
    return {{1.855F, 1.65F, 0.12F}, 0.9F, 0.55F, 2.5F,
            {"Bienvenue dans la chambre", "Clic gauche = se téléporter",
             "Clic droit maintenu = déplacer un objet"}};
}

nkentseu::NkString TexteDuPanneau(const PanneauAide &panneau) {
    nkentseu::NkString texte;
    for (nkentseu::NkVector<nkentseu::NkString>::SizeType i = 0; i < panneau.lignes.Size(); ++i) {
        if (i != 0) texte.Append('\n');
        texte.Append(panneau.lignes[i]);
    }
    return texte;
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
