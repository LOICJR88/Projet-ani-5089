# Interaction et déplacement

Les descriptions de meubles sont dans `assets/objets/*.nko`. Une description utilise des mètres et contient `id`, `nom`, `dimensions` (largeur, hauteur, profondeur) et `position` (centre de la boîte, coordonnées de la pièce). Les positions initiales de ces fichiers sont provisoires : elles ne sont pas des mesures au ruban et doivent être recalées dans le simulateur sur les photos et le plan de `docs/PIECE.md`.

`SceneObjets::ChargerDepuisDossier` charge les descriptions et refuse les identifiants dupliqués ou les dimensions invalides. `SaisieObjets` fournit la sélection par rayon, la prise, le suivi de la main et la pose.

Le premier déplacement est la téléportation par pointage vers le sol. La destination est limitée au rectangle de la chambre (3,71 m par 2,44 m) et à une portée maximale configurable. La tête et la main sont fournies par la boucle VR qui intègre ces modules.

Ces sources constituent la logique de module. Le dépôt n'a pas encore de boucle d'application ni de configuration de compilation : le branchement aux poses NKXR, aux événements de commande et à l'affichage des objets reste à faire dans le module de pièce.

## Branchement dans la boucle de pièce

Charger les descriptions une fois au démarrage. Le chemin est relatif au répertoire de lancement du simulateur et peut être remplacé par le chemin de ressources choisi par l'application.

```cpp
projet::interaction::SceneObjets scene;
std::string erreur;
if (!scene.ChargerDepuisDossier("assets/objets", erreur)) {
    std::cerr << erreur << '\n';
    return false;
}
```

À chaque mise à jour, construire un `Rayon` depuis la pose de pointage fournie par NKXR. À l'appui de la commande de saisie, appeler `ObjetSousRayon`, puis `Saisir` avec la pose de la main. Tant que l'objet est tenu, appeler `MettreAJourMain`; au relâchement, appeler `Poser`. La boucle de pièce reste responsable de dessiner les boîtes ou les modèles correspondants à `scene.Objets()`.

Pour le déplacement, appeler `TeleportationParPointage::Teleporter` sur le rayon de pointage. La fonction ne modifie pas la position du joueur si le rayon ne touche pas le sol dans les limites de la chambre. Le déplacement continu reste à ajouter comme second mode de l'étude.

Le panneau est fourni par `projet::interface::CreerPanneauAccueil()`. La boucle d'affichage peut utiliser `TexteDuPanneau` pour le contenu, `position`, `largeur` et `hauteur` pour son placement, et `EstLisibleDepuis` pour ne l'afficher qu'à une distance adaptée.
