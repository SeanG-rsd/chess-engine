#include <limits>
#include <iostream>
#include <chrono>

#include "chess_bot.hpp"
#include "bot_tables.hpp"
#include "move_list.hpp"
#include "move_generator.hpp"

ChessBot::ChessBot(int d, int side) : botDepth(d), botSide(side) {
    
}

float ChessBot::evaluate_board(const Board& b) {
    float eval = 0;
    for (int i = 0; i < 64; i++) {
        PieceType pt = b.pieceTypes[i];
        if (pt.pColor == nEmpty || pt.pType == nEmpty) continue;

        eval += (piece_values[pt.pType - nPawn]) * (pt.pColor == nBlack ? -1 : 1);
    }

    return eval;
}

float ChessBot::minimax(Board& b, int depth) {
    nodesSearched++;
    if (depth == 0) return evaluate_board(b);

    MoveList legalMoves;
    movegen::generate_legal(b, legalMoves);
    bool inCheck = movegen::is_in_check(b, b.sideToMove);

    if (legalMoves.count == 0) {
        if (inCheck) {
            return (MATE_VALUE + depth) * (b.sideToMove == nWhite ? -1 : 1);
        }
        return 0;
    }

    if (inCheck) depth++;

    if (b.sideToMove == botSide) {
        float minEval = std::numeric_limits<float>::max();

        for (int i = 0; i < legalMoves.count; i++) {
            b.make_move(legalMoves.moves[i]);

            float eval = minimax(b, depth - 1);

            b.unmake_move();

            minEval = std::min(eval, minEval);
        }

        return minEval;
    } else {
        float maxEval = std::numeric_limits<float>::min();

        for (int i = 0; i < legalMoves.count; i++) {
            b.make_move(legalMoves.moves[i]);

            float eval = minimax(b, depth - 1);

            b.unmake_move();

            maxEval = std::max(eval, maxEval);
        }

        return maxEval;
    }
}

Move ChessBot::get_best_move(Board& b) {
    MoveList legalMoves;
    movegen::generate_legal(b, legalMoves);

    nodesSearched = 0;
    int bestIdx = -1;
    float bestEval = std::numeric_limits<float>::max();

    auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < legalMoves.count; i++) {
        b.make_move(legalMoves.moves[i]);

        int eval = minimax(b, botDepth - 1);

        b.unmake_move();

        if (eval < bestEval) {
            bestIdx = i;
            bestEval = eval;
        }
    }

    std::cout << "Found best move: "; 
    movegen::print_move(legalMoves.moves[bestIdx]);
    std::cout << std::endl;

    auto end = std::chrono::steady_clock::now();

    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Elapsed time: " << elapsed.count() << " ms\n";
    std::cout << "Noves: " << nodesSearched << '\n';
    
    return legalMoves.moves[bestIdx];
}