#ifndef BOARD_HPP
#define BOARD_HPP

#include <cstdint>
#include <string>
#include <iostream>
#include <vector>

#include "chess_types.hpp"
#include "piece_type.hpp"
#include "move.hpp"
#include "board_state.hpp"

#define NUM_PIECES 6
#define BOARD_SIZE 8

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

    PieceType pieceTypes[64] = {
        {nBlack, nRook}, {nBlack, nKnight}, {nBlack, nBishop}, {nBlack, nQueen}, {nBlack, nKing}, {nBlack, nBishop}, {nBlack, nKnight}, {nBlack, nRook},
        {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn}, {nBlack, nPawn},
        {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty},
        {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty},
        {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty},
        {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty}, {nEmpty, nEmpty},
        {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn}, {nWhite, nPawn},
        {nWhite, nRook}, {nWhite, nKnight}, {nWhite, nBishop}, {nWhite, nQueen}, {nWhite, nKing}, {nWhite, nBishop}, {nWhite, nKnight}, {nWhite, nRook}
    };

    int sideToMove = 0;
    int castlingRights = 15;
    int enPassantSquare = 64;
    int noEnpassant = 64;
    int halfMove = 0;
    int fullMove = 0;
    std::uint64_t hash = 0;

    std::vector<BoardState> moveStack;

    std::string_view PIECE_CHARS = "PNBRQKpnbrqk";

    char char_at(int sq);

    void put_piece(int sq, PieceType pt);
    void remove_piece(int sq);
    void move_piece(int from, int to);
    std::uint64_t compute_hash() const;

// public:
    std::uint64_t get_piece_set(PieceType pt) const { return pieceBB[pt.pColor] & pieceBB[pt.pType]; }
    std::uint64_t get_white_pawns() const { return pieceBB[nPawn] & pieceBB[nWhite]; }
    std::uint64_t empty() const { return ~occupied(); }
    std::uint64_t occupied() const { return pieceBB[nWhite] | pieceBB[nBlack]; }

    PieceType get_piece_type(enumSquare sq) const { return pieceTypes[sq]; };
    void print_board();

    void make_move(const Move& m);
    void unmake_move();

    Board() { hash = compute_hash(); }
    Board(const std::string& initialState);
    ~Board();

};

#endif