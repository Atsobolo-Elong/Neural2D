# Nom du jeu : ***Neural2D***

# But du jeu

Une course de voitures en 2D, vue du dessus. Les adversaires ne suivent pas un tracé fixe : chacun est conduit par un prtit reseau de neurones évolutif. Le jeu aura une vue sur l'arrière des voitures.

# Personnages

Une ou deux voiture(s) dirigés par des humains et d'autres
dirigés par un réseau de neurone

# Règles du jeu

## Règle 1 : Déroulement de la course

Chaque course se déroule sur un circuit en 2D.
Tous les véhicules commencent sur une ligne de départ.
Le joueur doit effectuer un nombre déterminé de tours (3, 5 ou 10).
Le premier véhicule qui termine tous les tours gagne la course.

## Règle 2 : Contrôle des voitures

|Action | Joueur 1 |
|-------| ---------|
|Accélérer | Z |
|Freiner | S |
|Tourner à gauche | Q |
|Tourner à droite | D |

Les touches pourront être modifiées dans les paramètres.

## Règle 3 : Les voitures intelligentes

Si un joueur accélère beaucoup dans les lignes droites, l'IA essaie de mieux exploiter ces portions.
Si un joueur utilise toujours le même chemin, l'IA peut essayer de trouver une autre trajectoire pour le dépasser.
Attention : pour que l'IA apprenne réellement, il faut lui donner une méthode d'apprentissage, par exemple l'apprentissage par renforcement. Un réseau de neurones seul ne garantit pas qu'elle apprendra pendant la partie.

## Règle 4 : Les collisions

Les voitures peuvent entrer en collision.
Une collision entraîne une perte temporaire de vitesse.
Une collision contre les limites du circuit ralentit également le véhicule.
Les voitures ne peuvent pas traverser les obstacles.

## Bonus

Possibilité d'ajouter un système de bonus lors de la course (nitro, bouclier, etc) et un choix des niveaux du jeu (facile, moyen, difficile)

# Resultats

## Victoire

Être le premier à finir tous les tours. La course s'arrête lorsqu'une voiture a fini.

## Defaite

Une autre voiture a terminé ces tours avant le reste, ou la voiture est éliminée (100 % de dégâts).

## Score

le temps de course. Les **meilleurs temps** de chaque circuit et nombre de tours sont enregistrés.

## Le mode à deux

**Deux joueurs en réseau local** : une machine accueille la partie, l'autre la rejoint en saisissant son adresse IP. Le menu permet de choisir le circuit, le nombre de tours et le nombre de pilotes appris (0 ou 1).

# Auteurs

### ATSOBOLO AROON

### NKOA ESSONO