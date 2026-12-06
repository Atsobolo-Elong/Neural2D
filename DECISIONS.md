# DECISIONS

Une décision par entrée : le problème, deux options, le choix, la raison.

## S1 — Décision 1 : le mode à deux

- **Problème.** Le sujet prévoit le joueur « seul ou à deux en réseau ». Deux joueurs doivent voir la même partie, et un message perdu ne doit pas les faire diverger (minimum 7 du cahier).
- **Option 1.** Chaque machine calcule la course et on échange seulement les commandes des joueurs.
- **Option 2.** Une seule machine calcule la course (l'hôte) ; l'autre reçoit l'état de la course plusieurs fois par seconde et l'affiche.
- **Choix.** Option 2, en réseau local par NKNetwork. Le solo et le contre-la-montre restent disponibles sans réseau.
- **Raison.** Il n'existe qu'une seule course, chez l'hôte : le client ne calcule rien, donc il ne peut pas diverger. Un état perdu est remplacé par le suivant. Les pilotes appris tournent chez l'hôte seulement. Le test « deux copies de la logique » reste en place pour la logique locale, et on ajoute un test hôte → client : même état affiché.
- **Vérification prévue.** En S2, une sonde en boucle locale : accueillir, rejoindre, envoyer un message.
- **Repli.** Si la sonde échoue, deux joueurs sur une même machine ; la raison sera écrite ici.

## S1 — Décision 2 : les pilotes n'apprennent pas pendant la course

- **Option 1.** Apprentissage en ligne pendant la course (par exemple par renforcement).
- **Option 2.** Apprentissage hors partie, par évolution, avec des champions enregistrés.
- **Choix.** Option 2.
- **Raison.** C'est ce que demande le sujet. Un réseau de neurones seul n'apprend pas en jouant : il faudrait ajouter une méthode d'apprentissage, ce qui sort du sujet. L'entraînement hors partie est aussi la seule façon d'avoir un résultat reproductible (même graine, même champion).

## S1 — Décision 3 : une v1.0 resserrée, le reste en extensions

- **Option 1.** Tout promettre dans la fiche.
- **Option 2.** Une v1.0 qui couvre le minimum du cahier et le sujet ; le reste est listé comme extensions dans `docs/FICHE.md`.
- **Choix.** Option 2.
- **Raison.** Le rendu est noté sur la conformité à la fiche : mieux vaut promettre ce qu'on peut livrer.
- **Précisions de règles prises pour supprimer les doutes.** À 100 % de dégâts la voiture est éliminée (pas immobilisée) ; il n'y a pas de perte de contrôle par collision (seulement par l'huile) ; la pause n'existe pas en duel réseau ; le mode entraînement sans adversaires est le contre-la-montre ; le mot « entraînement » est réservé à l'entraînement des pilotes ; le bonus Turbo, proche de Nitro, est une extension.
