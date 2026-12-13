#pragma once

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

inline float EquipeX(float xPiece, float zPiece) { (void)xPiece; return zPiece + kLongueur * 0.5f; }
inline float EquipeZ(float xPiece, float zPiece) { (void)zPiece; return xPiece + kLargeur * 0.5f; }
inline float PieceX(float xEquipe, float zEquipe) { (void)xEquipe; return zEquipe - kLargeur * 0.5f; }
inline float PieceZ(float xEquipe, float zEquipe) { (void)zEquipe; return xEquipe - kLongueur * 0.5f; }

}