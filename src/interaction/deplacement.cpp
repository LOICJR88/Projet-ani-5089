#include "deplacement.hpp"

#include <cmath>

namespace projet::interaction {

TeleportationParPointage::TeleportationParPointage(float distanceMaximale) noexcept
    : distanceMaximale_(distanceMaximale > 0.0F ? distanceMaximale : 0.0F) {}

bool TeleportationParPointage::Destination(const Rayon &rayon, Vec3 &destination) const noexcept {
    if (rayon.direction.y >= -0.0001F) return false;
    const float distance = -rayon.origine.y / rayon.direction.y;
    if (distance <= 0.0F || distance > distanceMaximale_) return false;
    const Vec3 point{rayon.origine.x + rayon.direction.x * distance,
                     0.0F,
                     rayon.origine.z + rayon.direction.z * distance};
    if (point.x < 0.0F || point.x > 3.71F || point.z < 0.0F || point.z > 2.44F) return false;
    destination = point;
    return true;
}

bool TeleportationParPointage::Teleporter(const Rayon &rayon, Vec3 &positionJoueur) const noexcept {
    Vec3 destination;
    if (!Destination(rayon, destination)) return false;
    positionJoueur = destination;
    return true;
}

}
