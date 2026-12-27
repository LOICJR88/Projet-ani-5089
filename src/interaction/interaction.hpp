#pragma once

#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/String/NkString.h"

namespace projet::interaction {

struct Vec3 {
    float x = 0.0F;
    float y = 0.0F;
    float z = 0.0F;
};

struct Dimensions {
    float largeur = 0.0F;
    float hauteur = 0.0F;
    float profondeur = 0.0F;
};

struct Rayon {
    Vec3 origine;
    Vec3 direction;
};

struct ObjetInteractif {
    nkentseu::NkString id;
    nkentseu::NkString nom;
    Dimensions dimensions;
    Vec3 position;
    bool saisi = false;
    Vec3 decalageMain;
};

class SceneObjets {
public:
    bool ChargerDepuisDossier(const char *dossier, nkentseu::NkString &erreur);
    const nkentseu::NkVector<ObjetInteractif> &Objets() const noexcept;
    nkentseu::NkVector<ObjetInteractif> &Objets() noexcept;

private:
    nkentseu::NkVector<ObjetInteractif> objets_;
};

class SaisieObjets {
public:
    bool ObjetSousRayon(const Rayon &rayon, const SceneObjets &scene, nkentseu::NkString &idTrouve) const;
    bool Saisir(const nkentseu::NkString &id, Vec3 positionMain, SceneObjets &scene) const;
    void MettreAJourMain(Vec3 positionMain, SceneObjets &scene) const;
    bool Poser(const nkentseu::NkString &id, SceneObjets &scene) const;
};

}
