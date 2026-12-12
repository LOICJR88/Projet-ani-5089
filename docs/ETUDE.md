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

*À remplir pendant les passations (S5), dans docs/etude/.*

## Analyse

*À écrire après les passations (S5 et S6).*