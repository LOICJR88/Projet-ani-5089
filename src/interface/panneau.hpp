#pragma once

#include "../interaction/interaction.hpp"

#include <NKContainers/Sequential/NkVector.h>
#include <NKContainers/String/NkString.h>

namespace projet::panneau {

struct PanneauAide {
    projet::interaction::Vec3 position;
    float largeur = 0.8F;
    float hauteur = 0.5F;
    float distanceLisible = 2.5F;
    nkentseu::NkVector<nkentseu::NkString> lignes;
};

PanneauAide CreerPanneauAccueil();
nkentseu::NkString TexteDuPanneau(const PanneauAide &panneau);
bool EstLisibleDepuis(const PanneauAide &panneau,
                      projet::interaction::Vec3 positionTete) noexcept;

}
