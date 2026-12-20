#ifndef MOVE_GENERATOR_HPP
#define MOVE_GENERATOR_HPP

#include <cstdint>

#include "chess_types.hpp"
#include "move_tables.hpp"
#include "move_list.hpp"
#include "board.hpp"

namespace movegen {
    std::uint64_t w_single_push_targets(std::uint64_t wPawns, std::uint64_t empty);
    std::uint64_t w_double_push_targets(std::uint64_t wPawns, std::uint64_t empty);
    std::uint64_t b_single_push_targets(std::uint64_t bPawns, std::uint64_t empty);
    std::uint64_t b_double_push_targets(std::uint64_t bPawns, std::uint64_t empty);

    inline std::uint64_t knight_attacks(enumSquare sq) { return precom_knight_attacks[sq]; }
    inline std::uint64_t king_attacks(enumSquare sq) { return precom_king_attacks[sq]; }
    inline std::uint64_t pawn_attacks(enumSquare sq, int side) { return precom_pawn_attacks[side][sq]; }
    std::uint64_t bishop_attacks(std::uint64_t occupied, enumSquare sq);
    std::uint64_t rook_attacks(std::uint64_t occupied, enumSquare sq);
    std::uint64_t get_ray_attacks(std::uint64_t occupied, enumDir dir8, enumSquare sq);

    std::uint64_t attacks_to(std::uint64_t occupied, enumSquare sq, const Board& b);
    bool attacked(const Board& b, int sq, int bySide);
    bool is_in_check(const Board& b, int side);

    int pop_square(std::uint64_t& bb);
    void generate_psuedo_legal(const Board& b, MoveList& list);
    void generate_legal(Board& b, MoveList& list);

    void print_move_list(const MoveList& list);
    void print_move(const Move& m);
}

#endif