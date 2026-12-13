# S2 — premier mode de déplacement

**Problème.** La personne servie n'a jamais utilisé de casque. Un déplacement continu peut être rapide, mais il est moins confortable pour une première visite et peut provoquer un inconfort visuel.

**Options.** Téléportation par pointage au sol ; déplacement continu avec les commandes de déplacement.

**Choix.** Commencer par la téléportation par pointage.

**Raison.** Elle rend les déplacements discrets et permet de visiter la chambre sans imposer un mouvement continu de la caméra. Le déplacement continu sera ajouté comme second mode pour la comparaison chronométrée du protocole de l'étude. Le confort et les temps seront mesurés pendant les passations ; ce choix initial n'est pas présenté comme un résultat expérimental.

## S2, décision de Loïc : un seul repère pour la pièce

Le dessin (piece/Piece.h) utilise un repère centré au sol, la longueur sur z et la largeur sur x. Le code d'interaction de Franck suppose une origine dans un coin, avec la longueur sur x. Plutôt que de changer les fichiers de Franck, la conversion est écrite à un seul endroit, dans Piece.h (fonctions EquipeX, EquipeZ, PieceX, PieceZ), et appliquée dans main.cpp. Si l'origine de Franck est autre que le coin tête de lit, on ne modifie que ces quatre fonctions.