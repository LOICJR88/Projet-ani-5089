# Équipe

Projet VR « Une pièce réelle, rebâtie au mètre », classe ANI-IA-5089.
Dépôt : LOICJR88/Projet-ani-5089

## Membres

| Membre | Matricule | Rôle |
| --- | --- | --- |
| MBIDA NGUELE Paul Loïc | 22P032 | Chef de groupe |
| NGUI Franck Steve | 22P017 | Membre |

## Modules et responsables

| Module | Responsable | Contenu |
| --- | --- | --- |
| `src/piece/` | MBIDA NGUELE Paul Loïc | Pièce aux cotes, mètre virtuel, tête et deux yeux (écart interpupillaire, projection par œil), cadence et prédiction de pose, image soumise, deux backends, son placé |
| `src/interaction/` | NGUI Franck Steve | Objets chargés depuis des fichiers, saisie, pose et déplacement des objets, deux modes de déplacement, chronomètre de l'étude, sauvegarde et rechargement de la pièce |
| `src/interface/` | NGUI Franck Steve | Panneau lisible dans l'espace |

## Documents et livrables

| Document | Responsable |
| --- | --- |
| docs/PIECE.md | MBIDA NGUELE Paul Loïc |
| docs/ETUDE.md (protocole, passations, analyse) | MBIDA NGUELE Paul Loïc (passations avec NGUI Franck Steve) |
| docs/ESSAI.md | NGUI Franck Steve |
| Paquet Windows et release v1.0 | MBIDA NGUELE Paul Loïc |
| Vidéo | NGUI Franck Steve |
| RAPPORT.md | Les deux (assemblage : MBIDA NGUELE Paul Loïc) |

## Fichiers partagés

DECISIONS.md, MESURES.md et CREDITS.md : chacun y écrit ses propres lignes, avec ses propres commits.
Chacun tient son journal dans journal/<matricule>.md.

## Règles de travail

- Chacun travaille dans ses modules et sur sa branche (`loic`, `franck`), fusionnée dans `main`.
- Chacun commite depuis sa machine, avec une adresse déclarée sur le portail.
- Jamais de `git push --force`.