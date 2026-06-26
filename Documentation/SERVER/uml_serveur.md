# Diagramme UML — Partie serveur (Zappy)

## Présentation

La partie serveur du projet Zappy (`src/server`) implémente le serveur de jeu en C++.
Elle est organisée autour d'une classe centrale **`Server`** qui orchestre l'ensemble :
elle gère la boucle réseau (via `poll`), accepte les connexions des clients (joueurs IA
et clients graphiques), parse et dispatche les commandes, puis fait avancer la logique
du jeu.

Le modèle de données du jeu est représenté par les classes **`Player`** (un agent IA sur
la carte), **`Tile`** (une case de la carte et son contenu en ressources), **`Team`**
(une équipe et son nombre de joueurs) et **`GraphicClient`** (un client graphique connecté).
La communication bas niveau passe par **`Socket`** (encapsulation RAII d'un descripteur de
fichier réseau), utilisée à la fois par le serveur (socket d'écoute) et par chaque
**`Client`** connecté. Enfin, **`PlayerCommands`** regroupe toute la logique des commandes
du protocole joueur (`forward`, `look`, `inventory`, `broadcast`, `incantation`, etc.).

Les classes du domaine de jeu vivent dans le namespace `zappy`, tandis que les classes
de connexion réseau (`Socket`, `Client`) vivent dans le namespace `server`. La classe
`Server` et l'énumération `Direction` sont au niveau global.

## Diagramme de classes (PlantUML)

Copie/colle le bloc ci-dessous sur https://plantuml.com/fr/ (ou dans l'éditeur en ligne)
pour générer le diagramme.

```plantuml
@startuml ServeurZappy
title Partie serveur — Zappy (src/server)

' ============================================================
'  STYLE  — pas de linetype ortho (évite les flèches sur le texte),
'  routage par splines + espacement généreux.
' ============================================================
skinparam dpi 130
skinparam shadowing false
skinparam classAttributeIconSize 0
skinparam nodesep 55
skinparam ranksep 90
skinparam roundCorner 8
skinparam packageStyle rectangle
skinparam class {
  BorderThickness 1.3
  ArrowColor #45525E
  ArrowThickness 1.2
  FontSize 13
  FontStyle bold
  AttributeFontSize 11
  StereotypeFontSize 10
}

' ============================================================
'  COUCHE ORCHESTRATION
' ============================================================
class Server <<orchestrateur>> #FFE0B2 {
  .. Configuration ..
  - _port : int
  - _width : int
  - _height : int
  - _clientsNb : int
  - _freq : int
  - _running : bool
  .. Réseau ..
  - _serverSocket : Socket
  - _pollFds : vector<pollfd>
  .. Données de jeu ..
  - _teamNames : vector<string>
  - _teams : unordered_map<string, Team>
  - _clients : unordered_map<int, Client>
  - _players : unordered_map<int, Player>
  - _graphicClients : unordered_map<int, GraphicClient>
  - _tiles : map<pair<size_t,size_t>, Tile>
  .. Commandes ..
  - _playerCommandsHandler : PlayerCommands
  - _graphicCommands : map<string, function>
  - _playerCommands : map<string, function>
  == Initialisation ==
  + {static} parsingServer(ac, av) : Server
  + startServer() : int
  + setupPoll() : void
  + registerGuiCommands() : void
  + registerPlayerCommands() : void
  == Boucle réseau ==
  + pollLoop() : void
  + checkActivity() : void
  + acceptNewClient() : void
  + handleClientData(index) : void
  + removeClient(fd) : void
  == Traitement ==
  + parseCommand(input) : vector<string>
  + dispatchCommand(fd, input) : void
  + setPlayerTeamAndInit(team, fd) : void
  + processRequests() : void
  + processGameLogic() : void
  + help(fd) : void
}

' ============================================================
'  COUCHE RÉSEAU  (namespace server)
' ============================================================
package "server  ::  réseau" #E3F2FD {

  class Client #BBDEFB {
    - _team : string
    - _socket : Socket
    - _cmdBuffer : deque<vector<string>>
    - _fd : int
    == Accès ==
    + getClientTeam() : string&
    + getSocket() : Socket&
    + getCmdBuffer() : deque&
    + getFd() : int
    == Mutation ==
    + setClientTeam(team) : void
    + setSocket(socket&) : void
    + setfd(fd) : void
    + addToBuffer(cmdVec&) : void
  }

  class Socket <<RAII fd>> #BBDEFB {
    - _fd : int
    == Cycle de vie ==
    + create() : void
    + close() : void
    + getFd() : int
    == Côté serveur ==
    + setReuseAddr() : void
    + bind(port) : void
    + bind(ip, port) : void
    + listen() : void
    + accept(clientIp&) : Socket
    + accept() : Socket
    + getLocalPort() : int
    == Côté client ==
    + connect(ip, port) : void
    == Entrées / sorties ==
    + read(buf, size) : int
    + write(msg) : void
    + write(data, size) : void
  }
}

' ============================================================
'  COUCHE JEU  (namespace zappy)
' ============================================================
package "zappy  ::  jeu" #E8F5E9 {

  class PlayerCommands <<handler>> #C8E6C9 {
    - _Kdirection : map<pair<int,int>, size_t>
    == Déplacement ==
    + forward(player&, w, h, tiles&) : string
    + right(player&) : string
    + left(player&) : string
    == Perception ==
    + look(player, tiles&) : string
    + inventory(player) : string
    + connectNbr(player) : void
    == Interaction ==
    + broadcast(player, text, clients&, players&, w, h) : string
    + fork(player) : void
    + eject(player) : void
    + incantation(player) : void
    + takeObject(player, object) : void
    + setObject(player, object) : void
    == Utilitaire ==
    + getTrajectory(target&, bx, by, w, h) : size_t
  }

  class Player #C8E6C9 {
    - _level : size_t
    - _x : size_t
    - _y : size_t
    - _direction : Direction
    - _teamName : string
    - _fd : int
    .. Inventaire ..
    - _food : int
    - _linemate : int
    - _deraumere : int
    - _sibur : int
    - _mendiane : int
    - _phiras : int
    - _thystame : int
    .. Action courante ..
    - _currentAction : string
    - _inActionTimer : int
    - _actionduration : int
    == Méthodes ==
    + getInventory() : string
    + getDirection() : Direction
    + processAction() : void
    .. getters / setters / adders ..
  }

  class Tile #C8E6C9 {
    - _x : size_t
    - _y : size_t
    .. Ressources ..
    - _food : int
    - _linemate : int
    - _deraumere : int
    - _sibur : int
    - _mendiane : int
    - _phiras : int
    - _thystame : int
    - _playersOnTile : int
    == Méthodes ==
    + getTileContent() : string
    .. get / set / add / remove ..
  }

  class Team #C8E6C9 {
    - _name : string
    - _maxPlayers : int
    - _currentPlayers : int
    == Méthodes ==
    + getName() : string&
    + getMaxPlayers() : int
    + getCurrentPlayers() : int
    + setName(name) : void
    + setMaxPlayers(n) : void
    + setCurrentPlayers(n) : void
    + addCurrentPlayers(n) : void
    + subCurrentPlayers(n) : void
  }

  class GraphicClient #C8E6C9 {
    {field} (réservé — non implémenté)
  }

  enum Direction {
    NORTH
    EAST
    SOUTH
    WEST
  }
}

' ============================================================
'  RELATIONS
'  Directions explicites pour des arêtes courtes et lisibles.
' ============================================================

' --- Composition : Server possède le cycle de vie de tout ---
Server "1" *-left-  "1"    Client         : "_clients\n(par fd)"
Server "1" *--      "1"    Socket         : "_serverSocket"
Server "1" *-down-  "1"    PlayerCommands : "_handler"
Server "1" *-down-  "0..*" Player         : "_players"
Server "1" *-down-  "0..*" Tile           : "_tiles"
Server "1" *-down-  "0..*" Team           : "_teams"
Server "1" *-down-  "0..*" GraphicClient  : "_graphicClients"

' --- Chaque Client possède sa propre Socket ---
Client "1" *-down- "1" Socket : "_socket"

' --- Dépendances : PlayerCommands agit sur les entités (paramètres) ---
' .right. garde Player/Tile sur le même rang -> arêtes de composition courtes
PlayerCommands .right.> Player : "<<modifie>>"
PlayerCommands .right.> Tile   : "<<lit/écrit>>"
PlayerCommands ..> Client : "<<broadcast>>"

' --- Player s'oriente via l'énumération Direction ---
Player .down.> Direction : "<<oriente>>"

legend right
  |= Couleur |= Couche / Namespace |
  | <color:#E8A33D>███</color> | Orchestration — **Server** (global) |
  | <color:#4F8BD0>███</color> | Réseau — namespace **server** |
  | <color:#62A744>███</color> | Jeu — namespace **zappy** |
  | <b>*-—</b> | composition (possède le cycle de vie) |
  | <b>..></b> | dépendance (utilise en paramètre) |
endlegend

@enduml
```

## Lecture du diagramme

- **Composition (`*--`, losange plein)** : `Server` est propriétaire du cycle de vie de
  toutes les entités — la socket d'écoute, les `Client`, `Player`, `Tile`, `Team`,
  `GraphicClient` et l'unique gestionnaire `PlayerCommands`. Les cardinalités `0..*`
  reflètent les conteneurs (`unordered_map` / `map`) ; `Client` et `Socket` sont reliés
  « par fd » car indexés sur le descripteur de fichier. De même, **chaque `Client`
  possède sa propre `Socket`**.
- **Dépendance (`..>`, pointillés)** : `PlayerCommands` ne stocke pas les entités, il
  **agit dessus via les paramètres** — il modifie un `Player`, lit/écrit les `Tile`, et
  écrit vers les `Client` (broadcast). `Player` dépend de l'énumération `Direction` pour
  son orientation.
- **Couleurs / namespaces** : orange = orchestration (`Server`), bleu = couche réseau
  (`server`), vert = couche jeu (`zappy`). Voir la légende en bas à droite.
- **Lisibilité** : on n'utilise volontairement pas `linetype ortho` (qui faisait passer
  les flèches sur le texte) ; le routage par splines + les espacements `nodesep`/`ranksep`
  + les directions explicites (`-left-`, `-down-`) gardent les arêtes courtes et séparées.

## Notes de mise en page (à ajuster si besoin)

- Si le diagramme est trop large à l'écran, ajoute `left to right direction` juste après
  le `title` : la hiérarchie se déploie horizontalement.
- Les listes condensées (`.. get / set / add / remove ..`) peuvent être détaillées
  entièrement classe par classe si tu veux un rendu exhaustif — dis-le-moi.
- `GraphicClient` est volontairement marquée « réservé — non implémenté » : la classe
  existe dans `include/GraphicClient.hpp` mais n'a encore ni attribut ni méthode.
