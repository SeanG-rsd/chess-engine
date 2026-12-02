#ifndef BOARD_HPP
#define BOARD_HPP

#include <cstdint>

#define NUM_PIECES 6
#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

class Board {
private:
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
    std::uint64_t emptyBB = 0xFFFFFFFFFFFFFFFF;

    char print_vals[2] = {
        '.', 'X'
    };

public:
    enum PieceType {
        nWhite, // any white piece
        nBlack, // any black piece
        nPawn,
        nKnight,
        nBishop,
        nRook,
        nQueen,
        nKing
    };

    enum enumSquare {
        a8, b8, c8, d8, e8, f8, g8, h8,
        a7, b7, c7, d7, e7, f7, g7, h7,
        a6, b6, c6, d6, e6, f6, g6, h6,
        a5, b5, c5, d5, e5, f5, g5, h5,
        a4, b4, c4, d4, e4, f4, g4, h4,
        a3, b3, c3, d3, e3, f3, g3, h3,
        a2, b2, c2, d2, e2, f2, g2, h2,
        a1, b1, c1, d1, e1, f1, g1, h1
    };

    std::uint64_t get_piece_set(PieceType pt) const { return pieceBB[pt]; }
    std::uint64_t get_white_pawns() const { return pieceBB[nPawn] & pieceBB[nWhite]; }
    std::uint64_t get_empty() const { return emptyBB; }
    std::uint64_t get_board() const { return pieceBB[nWhite] | pieceBB[nBlack]; }

    void print_board(std::uint64_t board);

    Board();
    ~Board();

};

#endif