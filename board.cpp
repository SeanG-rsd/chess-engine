#include <iostream>

#include "board.hpp"
#include "piece_type.hpp"

Board::Board(const std::string& initialState) {
    
}

Board::~Board() {

}

void Board::print_board(std::uint64_t board) {
    std::uint64_t curr = board;
    char output[64];
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        int val = curr % 2;
        curr /= 2;
        output[i] = this->print_vals[val];
    }

    for (int y = BOARD_SIZE - 1; y >= 0; y--) {
        for (int x = BOARD_SIZE - 1; x >= 0; x--) {
            std::cout << output[BOARD_SIZE * y + x] << " ";
        }
        std::cout << '\n';
    }
}

PieceType Board::get_piece_type(enumSquare sq) const {
    // TODO
    return {nWhite, nKnight};
}