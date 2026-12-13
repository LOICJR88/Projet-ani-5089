#pragma once

#include "interaction.hpp"

namespace projet::interaction {

class TeleportationParPointage {
public:
    explicit TeleportationParPointage(float distanceMaximale = 8.0F) noexcept;
    bool Destination(const Rayon &rayon, Vec3 &destination) const noexcept;
    bool Teleporter(const Rayon &rayon, Vec3 &positionJoueur) const noexcept;

private:
    float distanceMaximale_;
};

}
