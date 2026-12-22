#include "move.hpp"
#include "board.hpp"

class ChessBot {
private:
    int botDepth;
    int nodesSearched;
    int botSide;
    Move bestMove;

    float evaluate_board(const Board& b);
    float minimax(Board& b, int depth);
public:
    ChessBot(int d, int side);
    Move get_best_move(Board& b);
};