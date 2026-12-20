#ifndef BOARD_STATE_HPP
#define BOARD_STATE_HPP

#include <cstdint>

#include "move.hpp"
#include "chess_types.hpp"

struct BoardState {
    Move move;
    std::uint8_t castlingRights;
    std::uint8_t enPassantSquare;
    std::uint8_t halfMoveClock;
    std::uint64_t hash;
    enumPiece capturedPiece;
};

#endif