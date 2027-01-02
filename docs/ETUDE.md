# Étude : deux modes de déplacement comparés

## Protocole

*Écrit et commité le 12 décembre 2026, avant la première passation.*

### Question

Quel mode de déplacement permet à une personne qui n'a jamais utilisé la réalité virtuelle de traverser une chambre plus vite, et lequel lui paraît le plus confortable ?

### Les deux modes comparés

- **Mode A : téléportation par pointage.** La personne désigne un point au sol et s'y déplace d'un coup.
- **Mode B : déplacement continu.** La personne avance, recule et tourne en continu avec les commandes de déplacement.

Les deux modes tournent dans le simulateur, sans casque, dans la même application et la même pièce (la chambre aux cotes mesurées de docs/PIECE.md).

### La tâche chronométrée

Partir de la porte, toucher le ventilateur, puis la fenêtre, puis revenir à la porte. Le chrono démarre quand la personne quitte la porte et s'arrête quand elle y revient. La tâche est identique pour les deux modes et pour toutes les personnes.

### Les participants

- Au moins **cinq personnes**, qui n'ont jamais utilisé de casque de réalité virtuelle.
- Elles ne font pas partie de l'équipe (ni Loïc, ni Franck).
- Chaque personne donne son accord avant de commencer. Elle reste identifiée par un code (P1, P2, P3...), sans nom dans le dépôt.

### Déroulement d'une passation

1. Explication de la tâche, lue à voix haute avec les mêmes mots pour tout le monde.
2. Pour le premier mode : **un essai libre de 2 minutes** (non chronométré), puis **trois passes chronométrées**.
3. Une note de confort de 1 (très pénible) à 5 (très confortable), donnée juste après les trois passes.
4. La même chose pour le second mode.
5. Une dernière question : quel mode préfères-tu ?

### Équilibrage de l'ordre

Pour éviter que l'ordre fausse les résultats, on alterne : P1, P3 et P5 commencent par le mode A, P2 et P4 par le mode B. Pour une sixième personne, on reprend la suite (P6 commence par B).

### Ce qu'on mesure

| Mesure | Comment |
| --- | --- |
| Temps de la tâche (en secondes) | Chronométrage de chaque passe, trois par mode |
| Erreurs | Nombre d'objets touchés par erreur ou de murs heurtés, par passe |
| Confort | Note de 1 à 5 par mode |
| Préférence | Mode choisi à la fin |

Le chronomètre de l'application sera utilisé dès qu'il sera disponible (S4). D'ici là, on chronomètre au téléphone, et on le note dans MESURES.md.

### Ce qu'on rend

- Résultats bruts dans `docs/etude/resultats.csv` : une ligne par passe, avec les colonnes `participant, ordre, mode, passe, temps_s, erreurs, date, machine`.
- Notes de confort et préférences dans `docs/etude/confort.csv`.
- Analyse de 4 pages dans la partie « Analyse » ci-dessous.

### Limites connues

- Le simulateur n'utilise pas de casque : on mesure la facilité de déplacement et le confort ressenti, pas le mal des transports en réalité virtuelle.
- Avec cinq personnes, l'analyse reste descriptive (moyennes, médianes, écarts) : on ne conclut pas à une différence statistiquement prouvée.
- Les participants sont des proches de l'équipe et ne représentent pas toute la population.

## Résultats bruts

Les données sont dans `docs/etude/resultats.csv` (une ligne par passe) et `docs/etude/confort.csv`. Cinq personnes (P1 à P5), trois passes chronométrées par mode, soit 15 passes par mode. Les adaptations du protocole sont dans `docs/etude/adaptations.md`.

| Personne | Mode passé en premier | Téléportation, moyenne (s) | Continu, moyenne (s) |
| --- | --- | --- | --- |
| P1 | téléportation | 32,94 | 20,70 |
| P2 | continu | 18,07 | 17,13 |
| P3 | téléportation | 11,16 | 10,24 |
| P4 | continu | 15,03 | 10,12 |
| P5 | téléportation | 11,32 | 8,69 |

## Analyse

### Temps de la tâche

| Mode | Moyenne (s) | Médiane (s) | Minimum (s) | Maximum (s) | Écart-type (s) |
| --- | --- | --- | --- | --- | --- |
| Téléportation | 17,70 | 15,24 | 7,40 | 38,47 | 8,93 |
| Continu | 13,37 | 12,21 | 6,36 | 34,77 | 6,97 |

Le déplacement continu est plus rapide en moyenne (13,37 s contre 17,70 s) et en médiane (12,21 s contre 15,24 s). Pour chacune des cinq personnes, la moyenne en continu est plus basse qu'en téléportation, quel que soit le mode passé en premier. L'écart est net pour P1 (12 s), P4 (5 s) et P5 (2,6 s), et inférieur à une seconde pour P2 et P3.

P1 est la personne la plus lente dans les deux modes. Sans P1, les moyennes sont de 13,89 s en téléportation et de 11,54 s en continu (12 passes par mode) : le sens de l'écart est le même, mais il est plus petit (2,35 s).

### Effet de l'ordre et de l'apprentissage

Les passes faites avec la téléportation en premier ont une moyenne de 18,47 s (9 passes, P1, P3 et P5) et celles faites en second de 16,55 s (6 passes, P2 et P4). En continu, 13,62 s en premier (P2 et P4) et 13,21 s en second (P1, P3 et P5). L'ordre ne semble pas changer le classement des modes, mais avec cinq personnes on ne peut pas mesurer son effet.

Par numéro de passe, la moyenne en continu descend de 16,56 s à 12,22 s puis 11,35 s, tirée par la première passe de P1 (34,77 s). En téléportation, elle reste entre 16,9 s et 19,0 s : les passes ne montrent pas d'apprentissage net.


### Erreurs

Les erreurs comptées sont des objets déplacés par erreur. En téléportation : 5 objets en tout, sur 3 passes (P2 : 3 puis 1, P4 : 1). En continu : 5 objets, tous dans une seule passe (la première passe de P1). Les deux modes totalisent donc le même nombre d'erreurs, réparties autrement : ni l'un ni l'autre ne produit de façon évidente plus d'erreurs. Aucun mur heurté n'a été compté.

### Confort et préférence

| Mode | Notes (P1 à P5) | Moyenne | Médiane |
| --- | --- | --- | --- |
| Téléportation | 5, 5, 5, 4, 5 | 4,8 | 5 |
| Continu | 3, 4, 5, 5, 4 | 4,2 | 4 |

Trois personnes préfèrent la téléportation (P1, P2, P5) et deux le déplacement continu (P3, P4). P3 précise que sa préférence pour le continu vient de l'habitude et que la téléportation est « aussi très bien » : ses deux notes de confort sont de 5.

### Ce que l'on peut dire

Dans notre simulateur, une personne qui n'a jamais utilisé la réalité virtuelle traverse la chambre en moyenne plus vite en déplacement continu qu'en téléportation par pointage, alors qu'elle note le confort de la téléportation un peu plus haut et que les préférences sont partagées. Le mode le plus rapide n'est donc pas forcément celui qu'on préfère.

### Limites

- Cinq personnes : l'analyse est descriptive, on ne conclut pas à une différence statistiquement prouvée.
- Les participants sont des proches de l'équipe, qui ne représentent pas toute la population.
- Le simulateur n'utilise pas de casque : on ne mesure pas le mal des transports en réalité virtuelle, seulement la facilité de déplacement et le confort ressenti.
- « Toucher » est défini par la distance (0,45 m du ventilateur, 0,40 m de la fenêtre), pas par un geste. Le ventilateur et la fenêtre sont dans le même coin, à environ 0,8 m l'un de l'autre : la tâche est surtout un aller-retour entre la porte et ce coin.
- P1 a passé les deux modes en deux séances, le soir du 1ᵉʳ janvier puis le matin du 2 janvier.
- Les passes en trop (quatrième passe, et cinquième pour P2) ne sont pas comptées.
- Trois passes terminées n'ont pas suivi le déroulement prévu : pour P2 en continu, un premier appui sur Espace n'a pas été suivi d'un retour à la porte ; pour P4 en téléportation et P5 en continu, une passe a été abandonnée, et la troisième passe a été faite après une relance de l'application, sans essai libre avant.
- Les erreurs sont comptées à la main, par un seul observateur.