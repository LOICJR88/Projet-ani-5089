#pragma once

// Cotes de la chambre, en metres, tirees de docs/PIECE.md.
// Repere de la piece (celui du dessin) : origine au centre du sol, y vers le haut,
// la longueur sur l'axe z, la largeur sur l'axe x.
// Fenetre sur le mur z = -longueur/2 ; porte sur le mur z = +longueur/2 ;
// mur de la tete de lit en x = -largeur/2.

namespace piece {

constexpr float kLongueur = 3.71f;
constexpr float kLargeur = 2.44f;
constexpr float kHauteur = 2.49f;

constexpr float kFenetreCoin = 0.57f;
constexpr float kFenetreL = 1.00f;
constexpr float kFenetreH = 1.18f;
constexpr float kFenetreBas = 0.93f;

constexpr float kPorteCoin = 1.64f;
constexpr float kPorteL = 0.73f;
constexpr float kPorteH = 1.97f;

// Source sonore : le bruit du dehors, au centre de la fenetre.
constexpr float kSonX = -kLargeur * 0.5f + kFenetreCoin + kFenetreL * 0.5f;
constexpr float kSonY = kFenetreBas + kFenetreH * 0.5f;
constexpr float kSonZ = -kLongueur * 0.5f;

// Repere de l'equipe (interaction, objets, teleportation, panneau) :
// origine dans le coin tete de lit (mur de la fenetre + mur de la tete),
// x le long du mur de la tete (la longueur, de la fenetre vers la porte),
// z le long du mur de la fenetre (la largeur, du mur de la tete vers l'autre cote),
// y vers le haut. A changer ICI SEULEMENT si Franck confirme une autre origine.

inline float EquipeX(float xPiece, float zPiece) { (void)xPiece; return zPiece + kLongueur * 0.5f; }
inline float EquipeZ(float xPiece, float zPiece) { (void)zPiece; return xPiece + kLargeur * 0.5f; }
inline float PieceX(float xEquipe, float zEquipe) { (void)xEquipe; return zEquipe - kLargeur * 0.5f; }
inline float PieceZ(float xEquipe, float zEquipe) { (void)zEquipe; return xEquipe - kLongueur * 0.5f; }

}