#include "interaction.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

namespace projet::interaction {
namespace {

bool IntersecteBoite(const Rayon &rayon, const ObjetInteractif &objet, float &distance) {
    const float demiX = objet.dimensions.largeur * 0.5F;
    const float demiY = objet.dimensions.hauteur * 0.5F;
    const float demiZ = objet.dimensions.profondeur * 0.5F;
    const float minimum[3] = {objet.position.x - demiX, objet.position.y - demiY, objet.position.z - demiZ};
    const float maximum[3] = {objet.position.x + demiX, objet.position.y + demiY, objet.position.z + demiZ};
    const float origine[3] = {rayon.origine.x, rayon.origine.y, rayon.origine.z};
    const float direction[3] = {rayon.direction.x, rayon.direction.y, rayon.direction.z};
    float proche = 0.0F;
    float loin = std::numeric_limits<float>::max();
    for (int axe = 0; axe < 3; ++axe) {
        if (std::abs(direction[axe]) < 0.000001F) {
            if (origine[axe] < minimum[axe] || origine[axe] > maximum[axe]) return false;
            continue;
        }
        float a = (minimum[axe] - origine[axe]) / direction[axe];
        float b = (maximum[axe] - origine[axe]) / direction[axe];
        if (a > b) std::swap(a, b);
        proche = std::max(proche, a);
        loin = std::min(loin, b);
        if (proche > loin) return false;
    }
    if (loin < 0.0F) return false;
    distance = proche > 0.0F ? proche : loin;
    return true;
}

bool LireObjet(const std::filesystem::path &fichier, ObjetInteractif &objet, std::string &erreur) {
    std::ifstream entree(fichier);
    if (!entree) {
        erreur = "Impossible d'ouvrir " + fichier.string();
        return false;
    }
    bool idLu = false;
    bool nomLu = false;
    bool dimensionsLues = false;
    bool positionLue = false;
    std::string ligne;
    while (std::getline(entree, ligne)) {
        if (ligne.empty()) continue;
        std::istringstream champs(ligne);
        std::string cle;
        champs >> cle;
        if (cle == "id") {
            champs >> objet.id;
            idLu = !objet.id.empty();
        } else if (cle == "nom") {
            champs >> std::quoted(objet.nom);
            nomLu = !objet.nom.empty();
        } else if (cle == "dimensions") {
            champs >> objet.dimensions.largeur >> objet.dimensions.hauteur >> objet.dimensions.profondeur;
            dimensionsLues = static_cast<bool>(champs);
        } else if (cle == "position") {
            champs >> objet.position.x >> objet.position.y >> objet.position.z;
            positionLue = static_cast<bool>(champs);
        }
    }
    if (!idLu || !nomLu || !dimensionsLues || !positionLue ||
        objet.dimensions.largeur <= 0.0F || objet.dimensions.hauteur <= 0.0F || objet.dimensions.profondeur <= 0.0F) {
        erreur = "Description d'objet invalide : " + fichier.string();
        return false;
    }
    return true;
}

}

bool SceneObjets::ChargerDepuisDossier(const std::filesystem::path &dossier, std::string &erreur) {
    std::vector<ObjetInteractif> charges;
    std::error_code code;
    if (!std::filesystem::is_directory(dossier, code) || code) {
        erreur = "Dossier d'objets introuvable : " + dossier.string();
        return false;
    }
    for (const auto &entree : std::filesystem::directory_iterator(dossier, code)) {
        if (code) {
            erreur = "Lecture du dossier impossible : " + dossier.string();
            return false;
        }
        if (!entree.is_regular_file() || entree.path().extension() != ".nko") continue;
        ObjetInteractif objet;
        if (!LireObjet(entree.path(), objet, erreur)) return false;
        const auto doublon = std::find_if(charges.begin(), charges.end(), [&](const ObjetInteractif &existant) {
            return existant.id == objet.id;
        });
        if (doublon != charges.end()) {
            erreur = "Identifiant d'objet en double : " + objet.id;
            return false;
        }
        charges.push_back(std::move(objet));
    }
    if (charges.size() < 5) {
        erreur = "Le dossier doit contenir au moins cinq descriptions .nko";
        return false;
    }
    std::sort(charges.begin(), charges.end(), [](const ObjetInteractif &a, const ObjetInteractif &b) {
        return a.id < b.id;
    });
    objets_ = std::move(charges);
    erreur.clear();
    return true;
}

const std::vector<ObjetInteractif> &SceneObjets::Objets() const noexcept { return objets_; }
std::vector<ObjetInteractif> &SceneObjets::Objets() noexcept { return objets_; }

std::optional<std::string> SaisieObjets::ObjetSousRayon(const Rayon &rayon, const SceneObjets &scene) const {
    float distancePlusProche = std::numeric_limits<float>::max();
    std::optional<std::string> resultat;
    for (const ObjetInteractif &objet : scene.Objets()) {
        float distance = 0.0F;
        if (!objet.saisi && IntersecteBoite(rayon, objet, distance) && distance < distancePlusProche) {
            distancePlusProche = distance;
            resultat = objet.id;
        }
    }
    return resultat;
}

bool SaisieObjets::Saisir(const std::string &id, Vec3 positionMain, SceneObjets &scene) const {
    const auto objet = std::find_if(scene.Objets().begin(), scene.Objets().end(), [&](const ObjetInteractif &candidat) {
        return candidat.id == id;
    });
    if (objet == scene.Objets().end() || objet->saisi) return false;
    objet->saisi = true;
    objet->decalageMain = {objet->position.x - positionMain.x,
                           objet->position.y - positionMain.y,
                           objet->position.z - positionMain.z};
    return true;
}

void SaisieObjets::MettreAJourMain(Vec3 positionMain, SceneObjets &scene) const {
    for (ObjetInteractif &objet : scene.Objets()) {
        if (!objet.saisi) continue;
        objet.position = {positionMain.x + objet.decalageMain.x,
                          positionMain.y + objet.decalageMain.y,
                          positionMain.z + objet.decalageMain.z};
    }
}

bool SaisieObjets::Poser(const std::string &id, SceneObjets &scene) const {
    const auto objet = std::find_if(scene.Objets().begin(), scene.Objets().end(), [&](const ObjetInteractif &candidat) {
        return candidat.id == id;
    });
    if (objet == scene.Objets().end() || !objet->saisi) return false;
    objet->position.y = objet->dimensions.hauteur * 0.5F;
    objet->saisi = false;
    return true;
}

}
