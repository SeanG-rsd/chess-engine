#ifndef BOARD_HPP
#define BOARD_HPP

#include <cstdint>
#include <string>

#include "chess_types.hpp"
#include "piece_type.hpp"

#define NUM_PIECES 6
#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

class Board {
public:
    std::uint64_t pieceBB[8] = {
        0x000000000000FFFF,
        0xFFFF000000000000,
        0x00FF00000000FF00,
        0x4200000000000042,
        0x2400000000000024,
        0x8100000000000081,
        0x1000000000000010,
        0x0800000000000008
    };
    std::uint64_t occupiedBB; // occupied squares
    std::uint64_t emptyBB = 0x0000FFFFFFFF0000;

    char print_vals[2] = {
        '.', 'X'
    };

// public:
    std::uint64_t get_piece_set(PieceType pt) const { return pieceBB[pt.pColor] & pieceBB[pt.pType]; }
    std::uint64_t get_white_pawns() const { return pieceBB[nPawn] & pieceBB[nWhite]; }
    std::uint64_t get_empty() const { return emptyBB; }
    std::uint64_t get_board() const { return pieceBB[nWhite] | pieceBB[nBlack]; }

    PieceType get_piece_type(enumSquare sq) const;

    void print_board(std::uint64_t board);

    Board(const std::string& initialState);
    ~Board();

};

#endif