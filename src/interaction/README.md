# Interaction et déplacement

Les descriptions de meubles sont dans `assets/objets/*.nko`. Une description utilise des mètres et contient `id`, `nom`, `dimensions` (largeur, hauteur, profondeur) et `position` (centre de la boîte, coordonnées de la pièce). Les positions initiales de ces fichiers sont provisoires : elles ne sont pas des mesures au ruban et doivent être recalées dans le simulateur sur les photos et le plan de `docs/PIECE.md`.

`SceneObjets::ChargerDepuisDossier` charge les descriptions et refuse les identifiants dupliqués ou les dimensions invalides. `SaisieObjets` fournit la sélection par rayon, la prise, le suivi de la main et la pose.

Le premier déplacement est la téléportation par pointage vers le sol. La destination est limitée au rectangle de la chambre (3,71 m par 2,44 m) et à une portée maximale configurable. La tête et la main sont fournies par la boucle VR qui intègre ces modules.

Ces sources constituent la logique de module. Le dépôt n'a pas encore de boucle d'application ni de configuration de compilation : le branchement aux poses NKXR, aux événements de commande et à l'affichage des objets reste à faire dans le module de pièce.
