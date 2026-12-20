#include <bit>
#include <iostream>
#include <cassert>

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

void add_moves(MoveList& list, int from, std::uint64_t targets, int flags) {
    while (targets) {
        list.add(from, movegen::pop_square(targets), flags);
    }
}

void add_promotions(MoveList& list, int from, int to, bool capture) {
    int base = PROMOTION | (capture ? CAPTURE : 0);
    for (int piece = 0; piece < 4; piece++) {
        list.add(from, to, base | piece);
    }
}

std::uint64_t piece_attacks(int type, enumSquare sq, std::uint64_t occ) {
    switch (type) {
        case nKnight:
            return movegen::knight_attacks(sq);
        case nBishop:
            return movegen::bishop_attacks(occ, sq);
        case nRook:
            return movegen::rook_attacks(occ, sq);
        case nQueen:
            return movegen::rook_attacks(occ, sq) | movegen::bishop_attacks(occ, sq);
        case nKing:
            return movegen::king_attacks(sq);
    }
    return 0;
}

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

bool attacked(const Board& b, int sq, int bySide) {
    return attacks_to(b.occupied(), (enumSquare)sq, b) & b.pieceBB[bySide];
}

bool is_in_check(const Board& b, int side) {
    std::uint64_t king = b.pieceBB[side] & b.pieceBB[nKing];
    int sq = pop_square(king);
    assert(sq >= 0 && sq <= 63);
    return attacked(b, sq, side ^ 1);
}

int pop_square(std::uint64_t& bb) {
    int bitIdx = std::countr_zero(bb);
    bb &= bb - 1;
    return 63 - bitIdx;
}

void generate_psuedo_legal(const Board& b, MoveList& list) {
    int side = b.sideToMove;
    std::uint64_t us = b.pieceBB[side];
    std::uint64_t them = b.pieceBB[side ^ 1];
    std::uint64_t occ = us | them;

    for (int type = nKnight; type <= nKing; type++) {
        std::uint64_t pieces = b.pieceBB[type] & us;
        while (pieces) {
            int from = pop_square(pieces);
            std::uint64_t targets = piece_attacks(type, enumSquare(from), occ) & ~us;
            add_moves(list, from, targets & them, CAPTURE);
            add_moves(list, from, targets & ~them, QUIET);
        }
    }

    std::uint64_t pawns = b.pieceBB[nPawn] & us;
    std::uint64_t empty = ~occ;

    bool white = side == nWhite;
    int back = white ? 8 : -8;
    std::uint64_t promoRank = white ? 0xFF00000000000000 : 0x00000000000000FF;

    std::uint64_t single = white
      ? w_single_push_targets(pawns, empty)
      : b_single_push_targets(pawns, empty);

    std::uint64_t dbl = white
      ? w_double_push_targets(pawns, empty)
      : b_double_push_targets(pawns, empty);

    std::uint64_t t = single & ~promoRank;
    while (t) {
        int to = pop_square(t);
        list.add(to + back, to, QUIET);
    }

    t = single & promoRank;
    while (t) {
        int to = pop_square(t);
        add_promotions(list, to + back, to, false);
    }

    t = dbl;
    while (t) {
        int to = pop_square(t);
        list.add(to + 2 * back, to, DOUBLE_PUSH);
    }

    std::uint64_t p = pawns;
    while (p) {
        int from = pop_square(p);
        std::uint64_t caps = pawn_attacks((enumSquare)from, side) & them;
        add_moves(list, from, caps & ~promoRank, CAPTURE);
        t = caps & promoRank;
        while (t) {
            add_promotions(list, from, pop_square(t), true);
        }
    }

    if (b.enPassantSquare != b.noEnpassant) {
        std::uint64_t attackers = pawn_attacks((enumSquare)b.enPassantSquare, side ^ 1) & pawns;
        while (attackers) {
            list.add(pop_square(attackers), b.enPassantSquare, EP_CAPTURE);
        }
    }

    if (white) {
        if (
            b.castlingRights & 8
            && !(occ & (square_bit(f1) | square_bit(g1)))
            && !attacked(b, e1, nBlack)
            && !attacked(b, f1, nBlack)
        ) {
            list.add(e1, g1, KING_CASTLE);
        }
        if (
            b.castlingRights & 4
            && !(occ & (square_bit(d1) | square_bit(c1) | square_bit(b1)))
            && !attacked(b, e1, nBlack)
            && !attacked(b, d1, nBlack)
        ) {
            list.add(e1, c1, QUEEN_CASTLE);
        }
    } else {
        if (
            b.castlingRights & 2
            && !(occ & (square_bit(f8) | square_bit(g8)))
            && !attacked(b, e8, nWhite)
            && !attacked(b, f8, nWhite)
        ) {
            list.add(e8, g8, KING_CASTLE);
        }
        if (
            b.castlingRights & 1
            && !(occ & (square_bit(d8) | square_bit(c8) | square_bit(b8)))
            && !attacked(b, e8, nWhite)
            && !attacked(b, d8, nWhite)
        ) {
            list.add(e8, c8, QUEEN_CASTLE);
        }
    }
}

void generate_legal(Board& b, MoveList& list) {
    list.count = 0;
    MoveList psuedo;
    generate_psuedo_legal(b, psuedo);

    for (int i = 0; i < psuedo.count; i++) {
        b.make_move(psuedo.moves[i]);

        if (!is_in_check(b, b.sideToMove ^ 1)) {
            list.add(psuedo.moves[i]);
        }

        b.unmake_move();
    }
}

void print_move_list(const MoveList& list) {
    std::cout << "move count: " << list.count << '\n';
    for (int i = 0; i < list.count; i++) {
        movegen::print_move(list.moves[i]);
        std::cout << " ";
    }
}

void print_move(const Move& m) {
    int to = m.get_to();
    char toFile = 'a' + to % 8;
    char toRank = '8' - to / 8;
    int from = m.get_from();
    char fromFile = 'a' + from % 8;
    char fromRank = '8' - from / 8;
    std::cout << fromFile << fromRank << toFile << toRank;
}

}