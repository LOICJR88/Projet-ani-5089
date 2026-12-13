#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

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
    std::string id;
    std::string nom;
    Dimensions dimensions;
    Vec3 position;
    bool saisi = false;
    Vec3 decalageMain;
};

class SceneObjets {
public:
    bool ChargerDepuisDossier(const std::filesystem::path &dossier, std::string &erreur);
    const std::vector<ObjetInteractif> &Objets() const noexcept;
    std::vector<ObjetInteractif> &Objets() noexcept;

private:
    std::vector<ObjetInteractif> objets_;
};

class SaisieObjets {
public:
    std::optional<std::string> ObjetSousRayon(const Rayon &rayon, const SceneObjets &scene) const;
    bool Saisir(const std::string &id, Vec3 positionMain, SceneObjets &scene) const;
    void MettreAJourMain(Vec3 positionMain, SceneObjets &scene) const;
    bool Poser(const std::string &id, SceneObjets &scene) const;
};

}
