#include <bit>

#include "move_generator.hpp"
#include "board.hpp"

// Helpers only used in this file (these were the class's private members).
namespace {

uint64_t north_one(std::uint64_t board) {
    // TODO
    return board << 8;
}

uint64_t south_one(std::uint64_t board) {
    // TODO
    return board >> 8;
}

int bit_scan(std::uint64_t blocker, bool isNeg) {
    return isNeg ? 63 - std::countl_zero(blocker) : std::countr_zero(blocker);
}

bool is_negative_dir(enumDir dir8) { return dir8 == dSouth || dir8 == dSouthEast || dir8 == dSouthWest || dir8 == dEast; }

}

namespace movegen {

uint64_t w_single_push_targets(std::uint64_t wPawns, std::uint64_t empty) {
    return north_one(wPawns) & empty;
}

uint64_t w_double_push_targets(std::uint64_t wPawns, std::uint64_t empty) {
    const uint64_t rank4 = 0x00000000FF000000;
    uint64_t singlePush = w_single_push_targets(wPawns, empty);
    return north_one(singlePush) & empty & rank4;
}

uint64_t b_single_push_targets(std::uint64_t bPawns, std::uint64_t empty) {
    return south_one(bPawns) & empty;
}

uint64_t b_double_push_targets(std::uint64_t bPawns, std::uint64_t empty) {
    const uint64_t rank5 = 0x000000FF00000000;
    uint64_t singlePush = b_single_push_targets(bPawns, empty);
    return south_one(singlePush) & empty & rank5;
}

std::uint64_t bishop_attacks(std::uint64_t occupied, enumSquare sq) {
    return get_ray_attacks(occupied, dNorthWest, sq) |
    get_ray_attacks(occupied, dNorthEast, sq) |
    get_ray_attacks(occupied, dSouthWest, sq) |
    get_ray_attacks(occupied, dSouthEast, sq);
}

std::uint64_t rook_attacks(std::uint64_t occupied, enumSquare sq) {
    return get_ray_attacks(occupied, dNorth, sq) |
    get_ray_attacks(occupied, dEast, sq) |
    get_ray_attacks(occupied, dSouth, sq) |
    get_ray_attacks(occupied, dWest, sq);
}

std::uint64_t get_ray_attacks(std::uint64_t occupied, enumDir dir8, enumSquare sq) {
    std::uint64_t attacks = precom_ray_attacks[dir8][sq];
    std::uint64_t blocker = attacks & occupied;
    if (blocker) {
        int square = 63 - bit_scan(blocker, is_negative_dir(dir8));
        attacks ^= precom_ray_attacks[dir8][square];
    }
    return attacks;
}

std::uint64_t attacks_to(std::uint64_t occupied, enumSquare sq, const Board& b) {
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

}