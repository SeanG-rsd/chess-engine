#include "move_generator.hpp"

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

uint64_t MoveGenerator::knight_attacks(Board::enumSquare sq) {
    return 0;
}

uint64_t MoveGenerator::king_attacks(Board::enumSquare sq) {
    return 0;
}