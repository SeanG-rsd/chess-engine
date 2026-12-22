#include "board.hpp"
#include "move_generator.hpp"
#include "chess_types.hpp"
#include "perf_test.hpp"
#include "move_tables.hpp"
#include "chess_bot.hpp"

#include <string>
#include <iostream>
#include <bit>

int get_user_move(const MoveList& moveList) {
    movegen::print_move_list(moveList);
    std::cout << "\n : ";
    std::string input;
    std::cin >> input;
    std::cout << "your choice: " << input << std::endl;

    if (input.length() < 4 || input.length() > 5) return -1;
    int fromFile;
    if (input[0] < 'a' || input[0] > 'h') return -1;
    fromFile = input[0] - 'a';
    int fromSquare;
    if (input[1] < '1' || input[1] > '8') return -1;
    fromSquare = 63 - ((input[1] - '1') * 8 + (7 - fromFile));
    int toFile;
    if (input[2] < 'a' || input[2] > 'h') return -1;
    toFile = input[2] - 'a';
    int toSquare;
    if (input[3] < '1' || input[3] > '8') return -1;
    toSquare = 63 - ((input[3] - '1') * 8 + (7 - toFile));
    int promo = -1;
    if (input.length() == 5) {
        if (input[4] == 'n') promo = 0;
        if (input[4] == 'b') promo = 1;
        if (input[4] == 'r') promo = 2;
        if (input[4] == 'q') promo = 3; 

        if (promo == -1) return -1;
    }

    for (int i = 0; i < moveList.count; i++) {
        if (moveList.moves[i].get_from() != fromSquare) continue;
        if (moveList.moves[i].get_to() != toSquare) continue;
        if (moveList.moves[i].is_promotion()) {
            if (promo == -1) continue;
            if (moveList.moves[i].get_promo_type() != promo) continue;
        }

        return i;
    }

    return -1;
}

GameState is_game_over(const MoveList& moveList, const Board& b) {
    if (moveList.count == 0) {
        if (movegen::is_in_check(b, b.sideToMove)) return CHECKMATE;
        return STALEMATE;
    }

    if (b.halfMove >= 100) return HALF_MOVE;

    int matches = 0;
    for (int i = 4; i <= b.halfMove && i <= b.moveStack.size(); i += 2) {
        if (b.moveStack[b.moveStack.size() - i].hash == b.hash) {
            matches++;
        }
        if (matches == 2) return REPETITION;
    }

    if ((b.pieceBB[nPawn] | b.pieceBB[nQueen] | b.pieceBB[nRook]) == 0) {
        int knights = std::popcount(b.pieceBB[nKnight]);
        int bishops = std::popcount(b.pieceBB[nBishop]);
        
        if (bishops + knights <= 1) return INSUFFICIENT;
        if (knights == 0 &&
            ((b.pieceBB[nBishop] & light_squares) == 0 || (b.pieceBB[nBishop] & ~light_squares) == 0)) {
            return INSUFFICIENT;
        }
    }

    return PLAY;
}

int main() {
    std::string state = "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2";
    // Board board = Board(state);
    Board board = Board();
    ChessBot bot = ChessBot(4, nBlack);
    
    while (1) {
        board.print_board();
        MoveList list;
        movegen::generate_legal(board, list);
        
        GameState result = is_game_over(list, board);
        if (result != PLAY) {
            std::cout << "game over: " << result << '\n';
            break;
        }
        
        if (board.sideToMove == nWhite) {
            int move = -1;
            while (move == -1) {
                move = get_user_move(list);
                if (move == -1) {
                    std::cout << "invalid move...\n";
                }
            }

            board.make_move(list.moves[move]);
        } else {
            Move m = bot.get_best_move(board);

            board.make_move(m);
        }
    }

    return 0;
}