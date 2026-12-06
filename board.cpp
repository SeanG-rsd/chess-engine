#include <iostream>

#include "board.hpp"
#include "piece_type.hpp"

Board::Board(const std::string& initialState) {
    int i = 0;
    for (int j = 0; j < 8; j++) pieceBB[j] = 0;
    std::cout << initialState << '\n';
    bool enPassant = false;
    bool half = false;
    sideToMove = -1;
    halfMove = -1;
    castlingRights = 0;
    enPassantSquare = noEnpassant;
    for (char c : initialState) {
        if (c == '/') continue;
        else if (c >= '0' && c <= '8' && i < 64) i += c - '0';
        else if (i < 64) set_char(i++, c);
        else {
            if (c == ' ') {
                if (halfMove != -1) half = true;
                continue;
            }
            else if ((c == 'w' || c == 'b') && sideToMove == -1) sideToMove = c == 'b';
            else if (c == 'K' || c == 'Q' || c == 'k' || c == 'q') {
                if (c == 'K') castlingRights |= 8;
                else if (c == 'Q') castlingRights |= 4;
                else if (c == 'k') castlingRights |= 2;
                else if (c == 'q') castlingRights |= 1;
            }
            else if (c >= 'a' && c <= 'h') {
                enPassant = true;
                enPassantSquare = c - 'a';
            } 
            else if (enPassant) {
                enPassantSquare += (8 - (c - '0')) * 8;
                enPassant = false;
            } else if (c >= '0' && c <= '9') {
                if (!half) {
                    if (halfMove == -1) halfMove = 0;
                    halfMove = halfMove * 10 + (c - '0');
                } else {
                    fullMove = fullMove * 10 + (c - '0');
                }
            }
        }
    }

    occupiedBB = pieceBB[nWhite] | pieceBB[nBlack];
    emptyBB = ~occupiedBB;
}

Board::~Board() {

}

void Board::set_char(int sq, char c) {
    std::size_t i = PIECE_CHARS.find(c);
    if (std::string_view::npos == i) return;
    int color = i / 6;
    int piece = i % 6 + 2;
    std::uint64_t bit = square_bit(sq);

    pieceBB[color] |= bit;
    pieceBB[piece] |= bit;
}

char Board::char_at(int sq) {
    std::uint64_t bit = square_bit(sq);
    int color;
    if (pieceBB[nWhite] & bit) color = 0;
    else if (pieceBB[nBlack] & bit) color = 1;
    else return '.';

    for (int t = nPawn; t <= nKing; t++) {
        if (pieceBB[t] & bit) {
            return PIECE_CHARS[color * 6 + (t - nPawn)];
        }
    }
    return '?';
}

void Board::print_board() {
    for (int sq = a8; sq <= h1; sq++) {
        std::cout << char_at(sq) << ' ';
        if (sq % 8 == 7) std::cout << '\n';
    }
    std::cout << sideToMove << '\n';
    std::cout << castlingRights << '\n';
    std::cout << enPassantSquare << '\n';
    std::cout << halfMove << '\n';
    std::cout << fullMove << '\n';
}

PieceType Board::get_piece_type(enumSquare sq) const {
    // TODO
    return {nWhite, nKnight};
}