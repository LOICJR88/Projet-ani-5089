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


## Mesure du 16 décembre 2026 : avec le son placé et l'interaction

Même machine et même méthode que la mesure du 12 décembre : Release, synchronisation verticale coupée, simulateur, fenêtre de 960 × 480, 3 270 images mesurées (les 30 premières ignorées). La différence : la boucle joue maintenant le son placé (bruit rose en HRTF) et gère les objets, la saisie, la téléportation et le panneau. Pendant les essais, je n'ai attrapé aucun objet et je ne me suis pas téléporté.

| Essai | Conditions | Médiane | p99 | Maximum | Images au-dessus de 11,1 ms |
| --- | --- | --- | --- | --- | --- |
| 1 | non contrôlées | 8,02 ms | 9,02 ms | 454,47 ms | 16 sur 3 270 |
| 2 | non contrôlées | 8,33 ms | 16,55 ms | 1 394,68 ms | 42 sur 3 270 |
| 3 | refait sans autre programme ouvert, sans toucher à la souris | 8,34 ms | 8,90 ms | 16,80 ms | 5 sur 3 270 |
| 4 | idem | 8,34 ms | 16,42 ms | 17,42 ms | 48 sur 3 270 |

Pour mémoire, la mesure du 12 décembre (sans son ni interaction, un seul essai) donnait une médiane de 8,33 ms, un p99 de 8,94 ms, un maximum de 16,98 ms et 8 images sur 3 276 au-dessus de 11,1 ms.

### Ce que je lis

- La médiane est stable à 8,0 à 8,3 ms sur les quatre essais, comme avant l'ajout du son. Pour une image ordinaire, je ne vois pas de coût supplémentaire.
- Les essais 1 et 2 ont deux arrêts très longs (454 ms et 1 395 ms). Je ne sais pas leur cause. Ils ne sont pas revenus dans les essais 3 et 4, faits avec les autres programmes fermés : c'est compatible avec un effet de l'ordinateur à ce moment-là, mais je ne l'ai pas prouvé.
- Les essais 3 et 4, faits dans les mêmes conditions, diffèrent : 5 images au-dessus du budget d'un côté, 48 de l'autre, avec un p99 de 8,90 ms puis de 16,42 ms. Dans l'essai 4, ces images durent environ le double de la normale (16 à 17 ms). Je pense à un créneau de 8,3 ms manqué de temps en temps, sans l'avoir vérifié.

### Limites

- La mesure d'avant le son n'a été faite qu'une fois : je ne peux donc pas dire si le son ou l'interaction modifie la fréquence des images longues.
- Comme avant, le travail par image est mesuré après l'attente de l'image et il comprend l'attente de l'affichage dans `Present` : ce n'est pas un coût de calcul pur.
- Réglage d'alimentation de l'ordinateur non relevé pendant ces essais.
- Prochaine étape (S4) : répéter plusieurs essais avec et sans le son, avec la même méthode, pour voir si la queue change.