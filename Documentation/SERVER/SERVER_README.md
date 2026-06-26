# Documentation du serveur Zappy

## Sommaire

1. [Démarrage](#démarrage)
2. [Structure des fichiers](#structure-des-fichiers)
3. [Boucle principale](#boucle-principale)
4. [Gestion des connexions](#gestion-des-connexions)
5. [Gestion des commandes](#gestion-des-commandes)
6. [Logique de jeu](#logique-de-jeu)
7. [Commandes joueurs](#commandes-joueurs)
8. [Commandes GUI](#commandes-gui)
9. [Données du monde](#données-du-monde)
10. [Condition de victoire](#condition-de-victoire)

---

## Démarrage

Le serveur se lance via `main.cpp`. Il parse les arguments puis appelle `startServer()`.

### Arguments attendus

| Option | Description | Obligatoire |
|--------|-------------|-------------|
| `-p`   | Port d'écoute | Oui |
| `-x`   | Largeur de la map | Oui |
| `-y`   | Hauteur de la map | Oui |
| `-n`   | Noms des équipes (plusieurs valeurs possibles) | Oui |
| `-c`   | Nombre de clients max par équipe | Oui |
| `-f`   | Fréquence du serveur (défaut : 100) | Non |

Si un argument obligatoire est manquant ou invalide, le serveur affiche l'aide et retourne le code 84.

### Exemple

```
./zappy_server -p 4242 -x 10 -y 10 -n team1 team2 -c 5 -f 10
```

---

## Structure des fichiers

```
src/server/
├── main.cpp                             # Point d'entrée
├── parsing/
│   └── parsing.cpp                      # Parsing des arguments CLI
├── data/
│   ├── Egg.cpp                          # Objet Egg (oeuf avec UUID)
│   ├── Team.cpp                         # Objet Team (equipe + slots + oeufs)
│   └── Tile.cpp                         # Objet Tile (case de la map + contenu)
├── clients/
│   ├── Client.cpp                       # Objet Client (socket + buffer de commandes)
│   ├── Player.cpp                       # Objet Player (position, inventaire, niveau)
│   ├── PlayerCommands.cpp               # Implementation des commandes joueur
│   ├── GraphicCommands.cpp              # Generation des messages GUI
│   └── RequirementsIncantation.cpp      # Verification des prerequis d'incantation
└── serverHandling/
    ├── server.cpp                       # Constructeur + boucle principale
    ├── worldHandling.cpp                # Logique monde (faim, actions, ressources)
    ├── commands/
    │   ├── serverCommands.cpp           # Dispatch des commandes + processRequests
    │   ├── serverGuiCmdsHandling.cpp    # Enregistrement commandes GUI
    │   └── serverPlayerCmdsHandling.cpp # Enregistrement commandes joueur
    └── network/
        ├── socket.cpp                   # Classe Socket (wrappeur syscalls réseau)
        └── serverConnections.cpp        # poll, accept, lecture, déconnexion
```

---

## Boucle principale

Définie dans `server.cpp` -> `startServer()` :

```
setupPoll()       -> initialise le fd serveur dans pollfd, _running = true
setupWorld()      -> spawn des oeufs + ressources, init des durees d'actions

while (_running):
    pollLoop()         -> attend activite reseau (poll avec timeout dynamique)
    processRequests()  -> execute les commandes en attente
    processGameLogic() -> gere la faim, les actions en cours, le respawn des ressources
```

Le timeout du poll est calculé dynamiquement : il vaut le temps restant avant le prochain événement planifié (prochaine faim ou fin d'action d'un joueur).

---

## Gestion des connexions

Fichier : serverHandling/network/serverConnections.cpp

### Accepter un client

Quand le fd du serveur est lisible, acceptNewClient() est appelé :
- Crée un socket client via `accept()`
- Ajoute le fd à `_pollFds`
- Crée un objet `Client` avec le statut `"None"` (pas encore d'équipe)
- Envoie `WELCOME\n` au client

### Lire les données d'un client

handleClientData() lit jusqu'à 1024 octets, strip les \n trailing, puis appelle dispatchCommand().

### Déconnecter un client

removeClient() :
- Ferme le socket
- Supprime le client de `_clients`
- Si c'est un joueur : notifie les GUI (pdi), soustrait le joueur de son équipe
- Supprime le fd de `_pollFds`

### Initialisation de l'équipe

Après le `WELCOME`, le client doit envoyer le nom de son équipe :
- `"GRAPHIC"` -> le client devient un observateur GUI
- Nom d'équipe valide avec slots libres -> crée un `Player` sur la position du dernier oeuf de l'équipe, envoie le nombre de slots restants + les dimensions de la map, notifie les GUI (`ebo`, `pnw`)
- Équipe inconnue ou pleine -> `ko unknown team "..."\n`

---

## Gestion des commandes

Fichier : `serverHandling/commands/serverCommands.cpp`

### dispatchCommand()

Appelé à chaque message reçu d'un client :

1. Parse la commande en tokens (split par espaces)
2. Si le client n'a pas encore d'équipe (`"None"`) -> tente de l'initialiser avec `setPlayerTeamAndInit()`
3. Si GUI -> cherche la commande dans `_graphicCommands`, l'ajoute au buffer (max 10 en attente), sinon répond `suc\n`
4. Si joueur -> cherche dans `_playerCommands`, l'ajoute au buffer (max 10 en attente), sinon répond `ko : unknown command "..."\n`

### processRequests()

Appelé à chaque tour de boucle, traite la première commande du buffer de chaque client :
- GUI : exécute immédiatement
- Joueur non occupé (`!_isBusy`) :
  - Cas `Incantation` : vérifie les prérequis, refuse avec `ko\n` si non satisfaits, sinon envoie `Elevation underway\n` et notifie les GUI (`pic`)
  - Cas `Fork` : notifie les GUI (`pfk`) avant de démarrer
  - Marque le joueur `busy`, enregistre la commande courante et calcule le temps de fin (`now + durée/freq`)
  - Retire la commande du buffer

### Durées des actions (en ticks, divisées par freq)

| Action | Durée |
|--------|-------|
| Forward | 7 |
| Right / Left | 7 |
| Look | 7 |
| Inventory | 1 |
| Broadcast | 7 |
| Connect_nbr | 0 |
| Fork | 42 |
| Eject | 7 |
| Take / Set | 7 |
| Incantation | 300 |

---

## Logique de jeu

Fichier : `serverHandling/worldHandling.cpp`

### loopHunger()

- Pour chaque joueur, vérifie si `nextHungerTime` est dépassé
- Si oui : retire 1 food de l'inventaire
- Si food <= 0 : envoie `dead\n` et supprime le client

Le timer de faim vaut `FOOD_TIMER / freq` secondes.

### loopAction()

- Pour chaque joueur `busy` dont le `actionEndTime` est dépassé :
  - Exécute la commande enregistrée (via `_playerCommands`)
  - Marque le joueur non occupé (`_isBusy = false`)
  - Vide la commande courante

### checkRessources()

- Toutes les `RESSOURCE_SPAWN_TIMER / freq` secondes : appelle `spawnRessources()`

### spawnRessources()

Calcule la quantité cible de chaque ressource selon la densité par rapport à la surface de la map :

| Ressource | Densité |
|-----------|---------|
| food | 0.5 |
| linemate | 0.3 |
| deraumere | 0.15 |
| sibur | 0.1 |
| mendiane | 0.1 |
| phiras | 0.08 |
| thystame | 0.05 |

Pour chaque ressource manquante, parcourt aléatoirement les tiles et en ajoute jusqu'à atteindre la cible. Notifie les GUI (`bct`) pour chaque tile modifiée.

### spawnEggs()

Au démarrage, génère `clientsNb` oeufs par équipe à des positions aléatoires.

---

## Commandes joueurs

Fichier : `clients/PlayerCommands.cpp`

| Commande | Comportement | Réponse |
|----------|-------------|---------|
| `Forward` | Avance d'une case dans la direction actuelle (wrapping) | `ok\n` |
| `Right` | Tourne de 90° à droite | `ok\n` |
| `Left` | Tourne de 90° à gauche | `ok\n` |
| `Look` | Retourne le contenu des tiles visibles (triangle devant, taille = niveau) | `[tile0,tile1,...]\n` |
| `Inventory` | Retourne l'inventaire du joueur | `[food n, sibur n, ...]\n` |
| `Broadcast text` | Envoie un message à tous les joueurs avec la direction source calculée | `ok\n` + `message k, text\n` aux autres |
| `Connect_nbr` | Retourne le nombre de slots libres dans l'équipe | `n\n` |
| `Fork` | Crée un oeuf sur la case courante, augmente les slots max de l'équipe | `ok\n` |
| `Eject` | Pousse tous les joueurs de la case dans la direction du regard | `ok\n` / `eject: k\n` aux éjectés |
| `Take object` | Prend une ressource sur la case courante | `ok\n` / `ko\n` |
| `Set object` | Pose une ressource de l'inventaire sur la case | `ok\n` / `ko\n` |
| `Incantation` | Lance une incantation si les prérequis sont remplis | `Elevation underway\n` puis `Current level: n\n` / `ko\n` |

### Broadcast et direction

La direction `k` (de 0 à 8) indique au receveur d'où vient le message :
- `0` = même case
- `1` à `8` = direction relative selon l'orientation du receveur

### Look

Le champ de vision est un triangle devant le joueur. Au niveau `n`, le joueur voit `n+1` rangées :
- rangée 0 : la case du joueur (1 tile)
- rangée 1 : 3 tiles
- rangée `n` : `2n+1` tiles

La map est torique (les bords se connectent).

---

## Commandes GUI

Fichier : `clients/GraphicCommands.cpp` et `serverHandling/commands/serverGuiCmdsHandling.cpp`

### Commandes reçues par le serveur depuis le GUI

| Commande | Description | Réponse |
|----------|-------------|---------|
| `msz` | Taille de la map | `msz x y\n` |
| `bct x y` | Contenu d'une tile | `bct x y food linemate deraumere sibur mendiane phiras thystame egg\n` |
| `mct` | Contenu de toutes les tiles | plusieurs `bct ...\n` |
| `tna` | Liste des équipes | plusieurs `tna teamName\n` |
| `sgt` | Fréquence actuelle | `sgt f\n` |
| `sst f` | Modifier la fréquence | `sst f\n` / `sbp\n` si invalide |
| `ppo #n` | Position d'un joueur | `ppo #n x y dir\n` |
| `plv #n` | Niveau d'un joueur | `plv #n level\n` |
| `pin #n` | Inventaire d'un joueur | `pin #n food linemate ...\n` |

### Notifications envoyées automatiquement par le serveur aux GUI

| Message | Déclencheur |
|---------|-------------|
| `pnw #fd x y dir level team\n` | Nouveau joueur connecté |
| `pdi #fd\n` | Joueur déconnecté / mort |
| `ppo #fd x y dir\n` | Joueur s'est déplacé ou tourné |
| `pbc #fd text\n` | Joueur a broadcasté |
| `pfk #fd\n` | Joueur a lancé Fork |
| `enw #egg #fd x y\n` | Oeuf pondu |
| `ebo #egg\n` | Oeuf éclos (joueur connecté dessus) |
| `edi #egg\n` | Oeuf détruit (par Eject) |
| `pgt #fd resource\n` | Joueur a pris une ressource |
| `pdr #fd resource\n` | Joueur a posé une ressource |
| `pic x y level #fd\n` | Incantation commencée |
| `pie x y R\n` | Fin d'incantation (`R=S` succès, `R=F` échec) |
| `seg teamName\n` | Fin de partie, équipe gagnante |
| `bct x y ...\n` | Tile mise à jour (spawn de ressource) |

---

## Données du monde

### Tile

Chaque case de la map contient une `std::map<string, double>` de ressources. Les ressources possibles : `food`, `linemate`, `deraumere`, `sibur`, `mendiane`, `phiras`, `thystame`, `egg`, `player`.

### Team

Une équipe possède :
- Un nom
- Un compteur de joueurs actuels (`_currentPlayers`)
- Un maximum de joueurs (`_maxPlayers`, augmenté par Fork)
- Une liste d'oeufs (`std::vector<Egg>`)

### Egg

Chaque oeuf a un UUID généré via `uuid_generate()`, une position (x, y) et un nom d'équipe.

### Player

Un joueur démarre au niveau 1, orienté NORTH, avec 10 food dans l'inventaire. Son inventaire contient : `food`, `linemate`, `deraumere`, `sibur`, `mendiane`, `phiras`, `thystame`.

---

## Condition de victoire

Vérifiée après chaque incantation réussie (`checkWinCondition()`) :
- Une équipe gagne si elle a **au moins 6 joueurs actifs** ET **au moins 6 d'entre eux sont au niveau 8**
- Le serveur envoie `seg teamName\n` à tous les GUI et s'arrête (`_running = false`)

---

## Prérequis d'incantation

Les ressources **et** joueurs requis sur la tile pour passer au niveau suivant :

| Niveau cible | Joueurs | linemate | deraumere | sibur | mendiane | phiras | thystame |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 2 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 3 | 2 | 1 | 1 | 1 | 0 | 0 | 0 |
| 4 | 2 | 2 | 0 | 1 | 0 | 2 | 0 |
| 5 | 4 | 1 | 1 | 2 | 0 | 1 | 0 |
| 6 | 4 | 1 | 2 | 1 | 3 | 0 | 0 |
| 7 | 6 | 1 | 2 | 3 | 0 | 1 | 0 |
| 8 | 6 | 2 | 2 | 2 | 2 | 2 | 1 |

Les ressources sont consommées sur la tile à la fin de l'incantation (si succès).
