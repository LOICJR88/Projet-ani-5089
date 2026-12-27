#include "interaction.hpp"

#include "NKFileSystem/NkDirectory.h"
#include "NKFileSystem/NkFile.h"
#include "NKMath/NkFunctions.h"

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
    float loin = 1.0e30F;
    for (int axe = 0; axe < 3; ++axe) {
        if (nkentseu::math::NkFabs(direction[axe]) < 0.000001F) {
            if (origine[axe] < minimum[axe] || origine[axe] > maximum[axe]) return false;
            continue;
        }
        float a = (minimum[axe] - origine[axe]) / direction[axe];
        float b = (maximum[axe] - origine[axe]) / direction[axe];
        if (a > b) { const float temp = a; a = b; b = temp; }
        if (a > proche) proche = a;
        if (b < loin) loin = b;
        if (proche > loin) return false;
    }
    if (loin < 0.0F) return false;
    distance = proche > 0.0F ? proche : loin;
    return true;
}

bool LireNombre(const char *&curseur, float &valeur) {
    while (*curseur == ' ' || *curseur == '\t') ++curseur;
    const char *debut = curseur;
    while (*curseur && *curseur != ' ' && *curseur != '\t') ++curseur;
    if (curseur == debut) return false;
    const nkentseu::NkString nombre(debut, static_cast<nkentseu::NkString::SizeType>(curseur - debut));
    return nombre.ToFloat(valeur);
}

bool LireObjet(const char *fichier, ObjetInteractif &objet, nkentseu::NkString &erreur) {
    const nkentseu::NkString contenu = nkentseu::NkFile::ReadAllText(fichier);
    if (contenu.Empty()) {
        erreur = "Impossible de lire ";
        erreur.Append(fichier);
        return false;
    }
    bool idLu = false;
    bool nomLu = false;
    bool dimensionsLues = false;
    bool positionLue = false;
    const char *curseur = contenu.CStr();
    while (*curseur) {
        while (*curseur == '\r' || *curseur == '\n' || *curseur == ' ' || *curseur == '\t') ++curseur;
        const char *debut = curseur;
        while (*curseur && *curseur != '\r' && *curseur != '\n') ++curseur;
        const nkentseu::NkString ligne(debut, static_cast<nkentseu::NkString::SizeType>(curseur - debut));
        const char *texte = ligne.CStr();
        if (ligne.StartsWith("id ")) {
            texte += 3;
            while (*texte == ' ' || *texte == '\t') ++texte;
            const char *fin = texte;
            while (*fin && *fin != ' ' && *fin != '\t') ++fin;
            objet.id = nkentseu::NkString(texte, static_cast<nkentseu::NkString::SizeType>(fin - texte));
            idLu = objet.id.Length() != 0;
        } else if (ligne.StartsWith("nom ")) {
            texte += 4;
            while (*texte == ' ' || *texte == '\t') ++texte;
            if (*texte == '"') {
                const char *debutNom = ++texte;
                while (*texte && *texte != '"') ++texte;
                objet.nom = nkentseu::NkString(debutNom, static_cast<nkentseu::NkString::SizeType>(texte - debutNom));
                nomLu = objet.nom.Length() != 0;
            }
        } else if (ligne.StartsWith("dimensions ")) {
            texte += 11;
            dimensionsLues = LireNombre(texte, objet.dimensions.largeur) &&
                             LireNombre(texte, objet.dimensions.hauteur) &&
                             LireNombre(texte, objet.dimensions.profondeur);
        } else if (ligne.StartsWith("position ")) {
            texte += 9;
            positionLue = LireNombre(texte, objet.position.x) &&
                          LireNombre(texte, objet.position.y) &&
                          LireNombre(texte, objet.position.z);
        }
    }
    if (!idLu || !nomLu || !dimensionsLues || !positionLue ||
        objet.dimensions.largeur <= 0.0F || objet.dimensions.hauteur <= 0.0F || objet.dimensions.profondeur <= 0.0F) {
        erreur = "Description d'objet invalide : ";
        erreur.Append(fichier);
        return false;
    }
    return true;
}

}

bool SceneObjets::ChargerDepuisDossier(const char *dossier, nkentseu::NkString &erreur) {
    if (!nkentseu::NkDirectory::Exists(dossier)) {
        erreur = "Dossier d'objets introuvable : ";
        erreur.Append(dossier);
        return false;
    }
    nkentseu::NkVector<ObjetInteractif> charges;
    const nkentseu::NkVector<nkentseu::NkString> fichiers = nkentseu::NkDirectory::GetFiles(dossier, "*.nko");
    for (nkentseu::NkVector<nkentseu::NkString>::SizeType i = 0; i < fichiers.Size(); ++i) {
        ObjetInteractif objet;
        if (!LireObjet(fichiers[i].CStr(), objet, erreur)) return false;
        for (nkentseu::NkVector<ObjetInteractif>::SizeType j = 0; j < charges.Size(); ++j) {
            if (charges[j].id == objet.id) {
                erreur = "Identifiant d'objet en double : ";
                erreur.Append(objet.id);
                return false;
            }
        }
        charges.PushBack(objet);
    }
    if (charges.Size() < 5) {
        erreur = "Le dossier doit contenir au moins cinq descriptions .nko";
        return false;
    }
    for (nkentseu::NkVector<ObjetInteractif>::SizeType i = 1; i < charges.Size(); ++i) {
        nkentseu::NkVector<ObjetInteractif>::SizeType j = i;
        while (j > 0 && charges[j].id < charges[j - 1].id) {
            ObjetInteractif temp = charges[j];
            charges[j] = charges[j - 1];
            charges[j - 1] = temp;
            --j;
        }
    }
    objets_ = charges;
    erreur.Clear();
    return true;
}

const nkentseu::NkVector<ObjetInteractif> &SceneObjets::Objets() const noexcept { return objets_; }
nkentseu::NkVector<ObjetInteractif> &SceneObjets::Objets() noexcept { return objets_; }

bool SaisieObjets::ObjetSousRayon(const Rayon &rayon, const SceneObjets &scene,
                                  nkentseu::NkString &idTrouve) const {
    float distancePlusProche = 1.0e30F;
    bool trouve = false;
    idTrouve.Clear();
    const nkentseu::NkVector<ObjetInteractif> &objets = scene.Objets();
    for (nkentseu::NkVector<ObjetInteractif>::SizeType i = 0; i < objets.Size(); ++i) {
        const ObjetInteractif &objet = objets[i];
        float distance = 0.0F;
        if (!objet.saisi && IntersecteBoite(rayon, objet, distance) && distance < distancePlusProche) {
            distancePlusProche = distance;
            idTrouve = objet.id;
            trouve = true;
        }
    }
    return trouve;
}

bool SaisieObjets::Saisir(const nkentseu::NkString &id, Vec3 positionMain, SceneObjets &scene) const {
    nkentseu::NkVector<ObjetInteractif> &objets = scene.Objets();
    for (nkentseu::NkVector<ObjetInteractif>::SizeType i = 0; i < objets.Size(); ++i) {
        ObjetInteractif &objet = objets[i];
        if (objet.id != id) continue;
        if (objet.saisi) return false;
        objet.saisi = true;
        objet.decalageMain = {objet.position.x - positionMain.x,
                              objet.position.y - positionMain.y,
                              objet.position.z - positionMain.z};
        return true;
    }
    return false;
}

void SaisieObjets::MettreAJourMain(Vec3 positionMain, SceneObjets &scene) const {
    nkentseu::NkVector<ObjetInteractif> &objets = scene.Objets();
    for (nkentseu::NkVector<ObjetInteractif>::SizeType i = 0; i < objets.Size(); ++i) {
        ObjetInteractif &objet = objets[i];
        if (!objet.saisi) continue;
        objet.position = {positionMain.x + objet.decalageMain.x,
                          positionMain.y + objet.decalageMain.y,
                          positionMain.z + objet.decalageMain.z};
    }
}

bool SaisieObjets::Poser(const nkentseu::NkString &id, SceneObjets &scene) const {
    nkentseu::NkVector<ObjetInteractif> &objets = scene.Objets();
    for (nkentseu::NkVector<ObjetInteractif>::SizeType i = 0; i < objets.Size(); ++i) {
        ObjetInteractif &objet = objets[i];
        if (objet.id != id) continue;
        if (!objet.saisi) return false;
        objet.position.y = objet.dimensions.hauteur * 0.5F;
        objet.saisi = false;
        return true;
    }
    return false;
}

}
