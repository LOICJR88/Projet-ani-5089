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


## Mesure du 23 décembre 2026 : coût de la stéréo

Objectif de S4 : mesurer ce que coûte le second œil. La période de l'image entière ne peut pas le montrer : elle reste à 8,33 ms quel que soit le dessin, avec un seul œil comme avec deux (médiane de 8,32 ms avec un œil, 8,34 ms avec deux). L'écran de l'ordinateur tourne à 120 Hz (la carte Intel UHD 630 pilote l'affichage), ce qui est cohérent avec ces 8,33 ms, sans que je l'aie prouvé. J'ai donc ajouté un chronomètre autour du seul dessin des deux yeux dans la boucle, sans l'attente de `Present`.

Méthode : Release, synchronisation verticale coupée, simulateur, fenêtre de 960 × 480, 3 270 images mesurées par essai (les 30 premières ignorées), son et interaction actifs, rien d'autre d'ouvert pendant les essais, souris immobile. L'option de lancement `--un-oeil` ne dessine que l'œil gauche (la moitié droite est remplie d'une couleur unie). Trois essais de chaque mode, en alternant.

| Essai | Médiane deux yeux | Médiane un œil | Rapport |
| --- | --- | --- | --- |
| 1 | 0,189 ms | 0,106 ms | 1,78 |
| 2 | 0,205 ms | 0,107 ms | 1,92 |
| 3 | 0,205 ms | 0,108 ms | 1,90 |

Moyenne des médianes : 0,200 ms à deux yeux, 0,107 ms à un œil, soit un rapport d'environ 1,87. Le p99 est de 0,287 à 0,302 ms à deux yeux et de 0,163 à 0,164 ms à un œil. Le maximum le plus haut est de 0,427 ms.

### Ce que je lis

- Le second œil coûte presque autant que le premier : le dessin à deux yeux prend environ 1,9 fois le dessin d'un seul œil. D'après le cours, la stéréo coûte de 1,5 à 1,8 fois ; ma valeur est un peu au-dessus, mais je mesure autre chose (la préparation de traits 2D côté processeur, pas un rendu 3D complet).
- Ce coût est faible devant le budget : 0,2 ms pour deux yeux, soit environ 2,4 % d'une image de 8,33 ms et 1,8 % du budget de 11,1 ms.

### Limites

- Deux essais à un œil, faits juste avant la série avec le même code, ont donné 0,092 et 0,093 ms. D'une série à l'autre, la médiane varie d'environ 15 % : le rapport est donc plutôt de 1,8 à 2,2.
- Le chronomètre couvre la préparation des traits côté processeur. Le travail de la carte graphique, qui part avec `Present`, n'est pas mesuré.
- Le mode à un œil remplit encore la moitié droite avec une couleur unie : ce petit coût est compté dans le temps « un œil ».
- Le simulateur dessine des traits 2D : sur un casque réel, avec un rendu 3D, le coût de la stéréo serait à remesurer.


## Optimisation du 23 décembre 2026 : les coins des boîtes calculés une fois

Constat de départ : pour chaque objet, `Boite` dessinait 12 arêtes et chaque arête ramenait ses deux extrémités dans le repère de l'œil, soit 24 transformations pour une boîte qui n'a que 8 coins. Changement : les 8 coins sont ramenés dans le repère de l'œil une seule fois, et les 12 arêtes réutilisent ces points (nouvelle fonction `SegmentLocal`). Le dessin à l'écran n'est pas censé changer.

Méthode : le même chronomètre que pour la stéréo (préparation du dessin, deux yeux, côté processeur, sans l'attente de `Present`), Release, 3 270 images par essai, mêmes conditions que la mesure de stéréo, ancien et nouvel exécutable lancés en alternance, trois fois chacun. L'ancien exécutable est celui du commit 87effe2.

| Essai | Médiane avant | Médiane après | p99 avant | p99 après |
| --- | --- | --- | --- | --- |
| 1 | 0,208 ms | 0,152 ms | 0,296 ms | 0,231 ms |
| 2 | 0,205 ms | 0,180 ms | 0,263 ms | 0,242 ms |
| 3 | 0,206 ms | 0,169 ms | 0,278 ms | 0,241 ms |

Moyenne des médianes : 0,206 ms avant, 0,167 ms après, soit environ 19 % de moins (de 12 % à 27 % selon l'essai). Moyenne des p99 : 0,279 ms avant, 0,238 ms après.

### Ce que je lis

- Le gain existe : dans les trois paires, la version modifiée est la plus rapide, et la pire médiane « après » (0,180 ms) est meilleure que la meilleure « avant » (0,205 ms).
- Il est petit en valeur absolue : 0,04 ms par image, soit environ 0,5 % d'une image de 8,33 ms. Il ne change rien à la durée de l'image, qui reste dictée par l'écran à 120 Hz.

### Limites

- Trois paires seulement, et l'ancienne version passait toujours en premier dans chaque paire : un effet d'ordre ne peut pas être exclu.
- La mesure ne concerne que la préparation des traits côté processeur, pas le travail de la carte graphique.
- Les objets visibles dans la scène de test étaient les cinq objets de Franck, avec la tête dans sa position de départ : le gain dépend du nombre d'objets dessinés.