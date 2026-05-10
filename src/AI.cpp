#include "AI.hpp"
#include <algorithm>
#include <climits>

/*
Minimax mode :
- maximizing = l’IA veut VICTOIRE (forcer l’autre à tomber à 0)
- position perdante = t’as 0 allumettes (t’as plus de move = tu perds)
- positions safe = multiples de 4 → l’adversaire galerera et finira par perdre
*/

int AI::minimax(int matchesLeft, bool isMaximizing) {
    // Base case : y’a plus d’allumettes, le dernier coup gagne
    // Si matchesLeft == 0, le joueur courant a zéro move -> il perd direct
    if (matchesLeft == 0) {
        // isMaximizing = tour de l’IA… mais elle peut rien prendre 
        return isMaximizing ? -1 : 1;
    }

    if (isMaximizing) {
        // Tour de l’IA : elle maximise le score pour clutch
        int best = INT_MIN;
        for (int take = 1; take <= std::min(3, matchesLeft); ++take) {
            int val = minimax(matchesLeft - take, false);
            best = std::max(best, val);
        }
        return best;
    } else {
        // Tour du joueur : il essaie de minimiser le score 
        int best = INT_MAX;
        for (int take = 1; take <= std::min(3, matchesLeft); ++take) {
            int val = minimax(matchesLeft - take, true);
            best = std::min(best, val);
        }
        return best;
    }
}

int AI::getBestMove(int matchesLeft) {
    int bestMove = 1;
    int bestVal = INT_MIN;

    for (int take = 1; take <= std::min(3, matchesLeft); ++take) {
        int val = minimax(matchesLeft - take, false);
        if (val > bestVal) {
            bestVal = val;
            bestMove = take;
        }
    }
    return bestMove;
}
