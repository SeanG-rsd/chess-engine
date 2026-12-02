#include <iostream>

#include "board.hpp"
#include "move_generator.hpp"

int main() {
    Board board = Board();
    MoveGenerator moveGenerator = MoveGenerator();
    // board.print_board(board.get_white_pawns());
    std::uint64_t w_single_push = moveGenerator.w_single_push_targets(board.get_white_pawns(), board.get_empty());
    // std::cout << "White Pawns: " << std::hex << w_single_push << "\n";
    board.print_board(board.get_board());
    // board.print_board(board.get_piece_set(Board::nKing) | board.get_piece_set(Board::nPawn));

    return 0;
}