#pragma once

class AI {
public:
    // Donne combien t’en prends
    int getBestMove(int matchesLeft);

private:
    // L’algo Minimax 
    int minimax(int matchesLeft, bool isMaximizing);
    int evaluate(int matchesLeft, bool isMaximizing); // éval (même si utilisée nulle part pr le moment lol)
};
