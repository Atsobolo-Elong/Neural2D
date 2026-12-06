# EQUIPE — AN2-J18 « Les pilotes qui apprennent la piste »

Projet en binôme, du 30 novembre 2026 au 10 janvier 2027. Jeu : **Neural2D (NeuralNetworkDriver)** (voir `docs/FICHE.md`).
Document arrêté en S1 (dimanche 6 décembre 2026).

## Les membres

| Membre | Compte GitHub | Rôle |
|---|---|---|
| ATSOBOLO ELONG AROON | `Atsobolo-Elong` | **Membre B** : réseau, écran, son, sauvegarde |
| NKOA ESSONO PIERRE CELESTIN ARISTIDE | `Akhen2` | **Membre A** : logique du jeu, intelligence des pilotes, tests de la logique |

## Qui est responsable de quoi

Un module a **un seul responsable**. L'autre membre peut le relire, mais n'y écrit pas sans prévenir.

| Dossier / fichier | Contenu | Responsable |
|---|---|---|
| `regles/` | Voitures, obstacles, bonus, piste, capteurs, collisions, dégâts, tours, score, victoire, défaite, pas de temps fixe | Aristide |
| `regles/ia/` et `regles/evolution/` | Réseau de neurones des pilotes, entraînement par évolution, champions | Aristide |
| `outils/entrainement/` | Programme console d'entraînement (sans fenêtre) | Aristide |
| `tests/` (logique) | Scénario rejoué, sauvegarde relue, deux copies de la logique, évolution reproductible, piste inconnue | Aristide |
| `ressources/` (planches d'images, pistes, champions) | Images animées, circuits, fichiers des champions | Aristide |
| `ecran/` | Fenêtre, boucle, menus, rendu, animations, texte, chargement en fil de travail | Aroon |
| `son/` | Musique et bruitages branchés sur les événements de la logique | Aroon |
| `reseau/` | Hôte, client, protocole, mesures de latence et de débit | Aroon |
| `tests/` (réseau, sauvegarde) | Hôte → client, perte de messages, sauvegarde brutale | Aroon |
| Sauvegarde (`ecran/persistance/`) | Écriture atomique, reprise, réglages, meilleurs temps | Aroon |
| `scripts/` et espace Jenga (`AN2-J18.jenga`) | Construction, lancement des tests, livraison | Aroon |
| `docs/FICHE.md`, `EQUIPE.md`, `DECISIONS.md`, `README.md` | Documents d'équipe (relus par les deux) | Aroon |
| `FORMAT.md` | Format du fichier de sauvegarde | Aristide |
| `CREDITS.md`, `MESURES.md` | Chacun écrit ses lignes (ses sources, ses mesures sur sa machine) | Les deux |
| `RAPPORT.md` | Chacun écrit sa partie | Les deux |
| `journal/<matricule>.md` | Journal personnel, une entrée par semaine | Chacun le sien |


## Façon de travailler

- Un dépôt GitHub public commun, un espace Jenga.
- Au moins **un commit utile par membre et par semaine** (dix lignes ou plus de code ou de document), poussé **au plus tard le samedi soir**.
- Chaque membre signe ses commits avec les adresses déclarées sur le portail. Les adresses ne sont écrites nulle part dans le dépôt.
- Pas de réécriture de l'historique. Les gros fichiers vont dans la release, pas dans l'historique. Le kit Canvas n'est pas recopié dans le dépôt.
- Travail à distance : une branche par tâche, fusion dans `main` après relecture de l'autre membre quand la tâche touche l'interface partagée.
