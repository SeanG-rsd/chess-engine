#include <iostream>

#include "move_generator.hpp"
#include "board.hpp"

uint64_t MoveGenerator::north_one(std::uint64_t board) {
    // TODO
    return board << 8;
}

uint64_t MoveGenerator::south_one(std::uint64_t board) {
    // TODO
    return board >> 8;
}

uint64_t MoveGenerator::w_single_push_targets(std::uint64_t wPawns, std::uint64_t empty) {
    return north_one(wPawns) & empty;
}

uint64_t MoveGenerator::w_double_push_targets(std::uint64_t wPawns, std::uint64_t empty) {
    const uint64_t rank4 = 0x00000000FF000000;
    uint64_t singlePush = w_single_push_targets(wPawns, empty);
    return north_one(singlePush) & empty & rank4;
}

uint64_t MoveGenerator::b_single_push_targets(std::uint64_t bPawns, std::uint64_t empty) {
    return south_one(bPawns) & empty;
}

uint64_t MoveGenerator::b_double_push_targets(std::uint64_t bPawns, std::uint64_t empty) {
    const uint64_t rank5 = 0x000000FF00000000;
    uint64_t singlePush = b_single_push_targets(bPawns, empty);
    return south_one(singlePush) & empty & rank5;
}

std::uint64_t MoveGenerator::bishop_attacks(std::uint64_t occupied, enumSquare sq) {
    return get_ray_attacks(occupied, dNorthWest, sq) |
    get_ray_attacks(occupied, dNorthEast, sq) |
    get_ray_attacks(occupied, dSouthWest, sq) |
    get_ray_attacks(occupied, dSouthEast, sq);
}

std::uint64_t MoveGenerator::rook_attacks(std::uint64_t occupied, enumSquare sq) {
    return get_ray_attacks(occupied, dNorth, sq) |
    get_ray_attacks(occupied, dEast, sq) |
    get_ray_attacks(occupied, dSouth, sq) |
    get_ray_attacks(occupied, dWest, sq);
}

std::uint64_t MoveGenerator::get_ray_attacks(std::uint64_t occupied, enumDir dir8, enumSquare sq) {
    std::uint64_t attacks = precom_ray_attacks[dir8][sq];
    std::uint64_t blocker = attacks & occupied;
    if (blocker) {
        int square = 63 - bit_scan(blocker, is_negative_dir(dir8));
        attacks ^= precom_ray_attacks[dir8][square];
    }
    return attacks;
}

int MoveGenerator::bit_scan(std::uint64_t blocker, bool isNeg) {
    if (!isNeg) {
        std::uint64_t debruijn64 = 0x03f79d71b4cb0a89;
        std::cout << "here\n";
        return index64_forward[((blocker & -blocker) * debruijn64) >> 58];
    } else {
        std::uint64_t debruijn64 = 0x03f79d71b4cb0a89;
        blocker |= blocker >> 1; 
        blocker |= blocker >> 2;
        blocker |= blocker >> 4;
        blocker |= blocker >> 8;
        blocker |= blocker >> 16;
        blocker |= blocker >> 32;
        return index64_backward[(blocker * debruijn64) >> 58];
    }
}

std::uint64_t MoveGenerator::attacks_to(std::uint64_t occupied, enumSquare sq, Board b) {
    std::uint64_t knights = b.pieceBB[nKnight];
    std::uint64_t kings = b.pieceBB[nKing];
    std::uint64_t bishopsQueens = b.pieceBB[nBishop] | b.pieceBB[nQueen];
    std::uint64_t rooksQueens = b.pieceBB[nRook] | b.pieceBB[nQueen];

    return (precom_pawn_attacks[nWhite][sq] & b.pieceBB[nBlack] & b.pieceBB[nPawn]) |
    (precom_pawn_attacks[nBlack][sq] & b.pieceBB[nWhite] & b.pieceBB[nPawn]) |
    (precom_knight_attacks[sq] & knights) |
    (precom_king_attacks[sq] & kings) |
    (bishop_attacks(occupied, sq) & bishopsQueens) |
    (rook_attacks(occupied, sq) & rooksQueens);
}