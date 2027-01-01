# Adaptations du protocole, écrites le 1er janvier 2027, avant la première passation

Le protocole de `docs/ETUDE.md` (écrit le 12 décembre 2026) ne change pas. Ce fichier précise comment l'application l'applique.

- **Chronomètre** : celui de l'application remplace le téléphone. Il part quand la personne s'éloigne de plus de 0,5 m du point de départ à la porte, et s'arrête quand elle y revient à moins de 0,5 m après être passée près du ventilateur puis de la fenêtre. Chaque passe écrit une ligne `[ETUDE] RESULTAT` dans le journal de l'application.
- **« Toucher »** : le ventilateur est touché quand la tête passe à moins de 0,45 m de son centre, et la fenêtre quand elle passe à moins de 0,40 m du point de la fenêtre au mur. C'est identique pour les deux modes.
- **Touches** : Espace place la personne à la porte et lance une nouvelle passe. En mode continu, les flèches déplacent la tête à 1,4 m/s et les murs la bloquent à 0,2 m. En mode téléportation, les flèches sont inactives et le clic gauche téléporte.
- **Erreurs** : comptées à la main par l'observateur (objets touchés par erreur, murs heurtés), comme prévu au protocole.
- **Limite** : le ventilateur et la fenêtre sont dans le même coin, à environ 0,8 m l'un de l'autre. La tâche est donc surtout un aller-retour entre la porte et ce coin.