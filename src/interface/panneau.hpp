#pragma once

#include "../interaction/interaction.hpp"

#include <string>
#include <vector>

namespace projet::interface {

struct PanneauAide {
    projet::interaction::Vec3 position;
    float largeur = 0.8F;
    float hauteur = 0.5F;
    float distanceLisible = 2.5F;
    std::vector<std::string> lignes;
};

PanneauAide CreerPanneauAccueil();
std::string TexteDuPanneau(const PanneauAide &panneau);
bool EstLisibleDepuis(const PanneauAide &panneau,
                      projet::interaction::Vec3 positionTete) noexcept;

}
