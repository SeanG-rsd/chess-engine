#ifndef MOVE_GENERATOR_HPP
#define MOVE_GENERATOR_HPP

#include <cstdint>

#include "chess_types.hpp"
#include "move_tables.hpp"
#include "board.hpp"

class MoveGenerator {
private:
    std::uint64_t north_one(std::uint64_t board);
    std::uint64_t south_one(std::uint64_t board);
    int bit_scan(std::uint64_t blocker, bool isNeg);
    bool is_negative_dir(enumDir dir8) { return dir8 == dSouth || dir8 == dSouthEast || dir8 == dSouthWest || dir8 == dEast; }

    const int index64_forward[64] = {
        0,  1, 48,  2, 57, 49, 28,  3,
        61, 58, 50, 42, 38, 29, 17,  4,
        62, 55, 59, 36, 53, 51, 43, 22,
        45, 39, 33, 30, 24, 18, 12,  5,
        63, 47, 56, 27, 60, 41, 37, 16,
        54, 35, 52, 21, 44, 32, 23, 11,
        46, 26, 40, 15, 34, 20, 31, 10,
        25, 14, 19,  9, 13,  8,  7,  6
    };

    const int index64_backward[64] = {
        0, 47,  1, 56, 48, 27,  2, 60,
        57, 49, 41, 37, 28, 16,  3, 61,
        54, 58, 35, 52, 50, 42, 21, 44,
        38, 32, 29, 23, 17, 11,  4, 62,
        46, 55, 26, 59, 40, 36, 15, 53,
        34, 51, 20, 43, 31, 22, 10, 45,
        25, 39, 14, 33, 19, 30,  9, 24,
        13, 18,  8, 12,  7,  6,  5, 63
    };

public:
    std::uint64_t w_single_push_targets(std::uint64_t wPawns, std::uint64_t empty);
    std::uint64_t w_double_push_targets(std::uint64_t wPawns, std::uint64_t empty);
    std::uint64_t b_single_push_targets(std::uint64_t bPawns, std::uint64_t empty);
    std::uint64_t b_double_push_targets(std::uint64_t bPawns, std::uint64_t empty);

    std::uint64_t knight_attacks(enumSquare sq) { return precom_knight_attacks[sq]; };
    std::uint64_t king_attacks(enumSquare sq) { return precom_king_attacks[sq]; };
    std::uint64_t pawn_attacks(enumSquare sq, int side) { return precom_pawn_attacks[side][sq]; }
    std::uint64_t bishop_attacks(std::uint64_t occupied, enumSquare sq);
    std::uint64_t rook_attacks(std::uint64_t occupied, enumSquare sq);
    std::uint64_t get_ray_attacks(std::uint64_t occupied, enumDir dir8, enumSquare sq);

    std::uint64_t attacks_to(std::uint64_t occupied, enumSquare sq, Board b);
};

#endif