#  Jeu de Nim — SFML | Méthode Minimax

Un jeu de Nim graphique avec une IA basée sur l'algorithme Minimax.


Stack: 
- FML 2.5+
- CMake 
- g++ / clang++ avec C++17

## Installation sur Debian

sudo apt-get install libsfml-dev cmake build-essential


## Build

mkdir build && cd build
cmake ..
make -j4


## Règles du jeu

- Il y a 15 allumettes au départ.
- À chaque tour, le joueur (ou l'IA) en prend 1, 2 ou 3.
- Celui qui prend la dernière allumette gagne.

## L'algorithme Minimax

L'IA utilise le Minimax pour explorer l'arbre de jeu :

```
minimax(matchesLeft, isMaximizing):
  if matchesLeft == 0:
    return -1 si c'est le tour de l'IA (elle perd)
    return +1 sinon (l'adversaire perd)
  
  if isMaximizing (IA):
    return max(minimax(left-1), minimax(left-2), minimax(left-3))
  else (joueur):
    return min(minimax(left-1), minimax(left-2), minimax(left-3))
```

Stratégie optimale : toujours laisser un multiple de 4 à l'adversaire.

