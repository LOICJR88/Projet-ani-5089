# Interaction et deplacement

Les descriptions des meubles sont dans `assets/objets/*.nko`. Elles utilisent des metres et contiennent `id`, `nom`, `dimensions` (largeur, hauteur, profondeur) et `position` (centre de la boite). `SceneObjets::ChargerDepuisDossier` les charge avec les types `NkString` et `NkVector`, refuse les identifiants dupliques et verifie les dimensions.

## Conventions de placement

Les positions sont exprimees en metres dans le repere de la piece. La coordonnee `position` indique le centre de l'objet; la pose au sol calcule donc `y` a partir de la moitie de sa hauteur.

Le ventilateur est centre en `(0.209, 0.589, 0.324)`. Sa base a un rayon de `0.174 m`, ce qui laisse `0.035 m` jusqu'au mur en x et `0.150 m` jusqu'au mur en z.

Les positions mesurees ne portent pas de marqueur provisoire dans les descriptions `.nko`.

`SaisieObjets` fournit la selection par rayon, la prise, le suivi de la main et la pose. La boucle appelle `ObjetSousRayon(rayon, scene, idTrouve)`, puis `Saisir(id, positionMain, scene)`. Tant que l'objet est tenu, elle appelle `MettreAJourMain`; au relachement, elle appelle `Poser(id, scene)`. La pose remet le centre de l'objet a mi-hauteur pour le poser sur le sol.

`ObjetSousRayon` renvoie `true` si un objet est touche et ecrit son identifiant dans `idTrouve`; en cas d'echec, la sortie est vide.

Le premier deplacement est la teleportation par pointage vers le sol. La destination est limitee au rectangle de la chambre (3,71 m par 2,44 m) et a une portee maximale configurable.

Le panneau d'aide est fourni par `projet::panneau::CreerPanneauAccueil()`. `TexteDuPanneau` renvoie un `NkString`; `position`, `largeur` et `hauteur` definissent son placement, et `EstLisibleDepuis` teste la distance de lecture.

`NkRender2D` ne propose pas de fonction de dessin de texte. Le kit expose `NkTextRenderer::DrawText(NkVec2f pos, const char *text, NkFontHandle font, float32 size, uint32 colorRGBA = 0xFFFFFFFF)` dans `NKRenderer/Tools/Text/NkTextRenderer.h`.
