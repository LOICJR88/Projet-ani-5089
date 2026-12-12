# Mesures

Chaque chiffre avec sa machine, sa méthode et sa date.

## Machine de Paul Loïc MBIDA NGUELE

- Processeur : Intel(R) Core(TM) i7-9750H @ 2,60 GHz
- Carte graphique : NVIDIA GeForce GTX 1660 Ti (dédiée, choisie par Vulkan ; une Intel UHD 630 est aussi présente)
- Système : Windows
- Kit : R3D 1.1.0, Jenga 2.12.1, API graphique retenue : Vulkan

## Temps d'image, chambre vide (jalon S1, mesuré pendant le S2)

| Date | Membre | Mesure | Valeur | Machine | Méthode |
| --- | --- | --- | --- | --- | --- |
| 2026-12-12 | Loïc | Période d'image, médiane | 8,33 ms | machine de Loïc | Simulateur NKXR, configuration Release, synchronisation verticale coupée, fenêtre 960 × 480, 3 276 images (les 30 premières ignorées), chronomètre NkChrono dans la boucle |
| 2026-12-12 | Loïc | Période d'image, p99 | 8,94 ms | machine de Loïc | idem |
| 2026-12-12 | Loïc | Période d'image, maximum | 16,98 ms | machine de Loïc | idem |
| 2026-12-12 | Loïc | Images au-dessus de 11,1 ms (budget à 90 Hz) | 8 sur 3 276 | machine de Loïc | idem |
| 2026-12-12 | Loïc | Travail par image, médiane | 8,15 ms | machine de Loïc | Du retour de WaitFrame à la fin de EndFrame, 3 275 images |
| 2026-12-12 | Loïc | Travail par image, p99 | 8,73 ms | machine de Loïc | idem |
| 2026-12-12 | Loïc | Travail par image, maximum | 16,86 ms | machine de Loïc | idem |

## Limites

- La pose de la tête est celle du simulateur, sans prédiction mesurée ici.
- Le travail par image comprend l'attente de l'affichage dans Present : il ne mesure pas le coût de calcul pur. Une mesure plus fine est prévue en S4.
- Mesures prises sans casque, la scène étant dessinée en lignes 2D.