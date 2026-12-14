#include "board.hpp"
#include "move_generator.hpp"
#include "chess_types.hpp"

#include <string>
#include <iostream>

int main() {
    std::string state = "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2";
    // Board board = Board(state);
    Board board = Board();
    // board.print_board(board.get_white_pawns());
    // std::uint64_t w_single_push = moveGenerator.w_single_push_targets(board.get_white_pawns(), board.get_empty());
    // std::cout << "White Pawns: " << std::hex << w_single_push << "\n";
    // board.print_board(board.get_board());
    // board.print_board(board.get_piece_set(Board::nKing) | board.get_piece_set(Board::nPawn));
    // board.print_board(moveGenerator.knight_attacks(h7));
    // for (int i = 0; i < 64; i++) {
    //     std::cout << i << '\n';
    //     board.print_board(moveGenerator.get_pawn_attacks((enumSquare)i, BLACK));
    // }
    // board.print_board(moveGenerator.get_ray_attacks(board.get_board(), dSouthEast, a7));
    board.print_board();
    MoveList list;
    movegen::generate_psuedo_legal(board, list);
    std::cout << "move count: " << list.count << '\n';
    for (int i = 0; i < list.count; i++) {
        movegen::print_move(list.moves[i]);
    }

    return 0;
}