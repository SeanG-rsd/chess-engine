#include <cassert>

#include "board.hpp"
#include "move_tables.hpp"

Board::Board(const std::string& initialState) {
    int i = 0;
    for (int j = 0; j < 8; j++) pieceBB[j] = 0;
    for (int j = 0; j < 64; j++) pieceTypes[j] = {nEmpty, nEmpty};
    bool enPassant = false;
    bool half = false;
    sideToMove = -1;
    halfMove = -1;
    castlingRights = 0;
    enPassantSquare = noEnpassant;
    for (char c : initialState) {
        if (c == '/') continue;
        else if (c >= '0' && c <= '8' && i < 64) i += c - '0';
        else if (i < 64) {
                std::size_t j = PIECE_CHARS.find(c);
                if (std::string_view::npos == j) return;
                int color = j / 6;
                int piece = j % 6 + 2;
                put_piece(i++, {(enumPiece)color, (enumPiece)piece});
        }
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

    hash = compute_hash();
}

Board::~Board() {

}

std::uint64_t Board::compute_hash() const {
    std::uint64_t computed = 0;

    for (int i = 0; i < 64; i++) {
        PieceType pt = pieceTypes[i];
        if (pt.pColor == nEmpty || pt.pType == nEmpty) continue;
        computed ^= zobrist_keys[(pt.pColor * 6 + (pt.pType - nPawn)) * 64 + i];
    }

    if (sideToMove == nBlack) computed ^= zobrist_keys[ZOBRIST_SIDE];

    for (int i = 0; i < 4; i++) {
        if (castlingRights & (1 << i)) computed ^= zobrist_keys[ZOBRIST_CASTLE + i];
    }

    if (enPassantSquare != noEnpassant) {
        computed ^= zobrist_keys[ZOBRIST_EP + (enPassantSquare % 8)];
    }

    return computed;
}

char Board::char_at(int sq) {
    PieceType pt = pieceTypes[sq];
    if (pt.pColor == nEmpty || pt.pType == nEmpty) return '.';

    return PIECE_CHARS[pt.pColor * 6 + (pt.pType - nPawn)];
}

void Board::put_piece(int sq, PieceType pt) {
    assert(pt.pColor != nEmpty);
    assert(pt.pType != nEmpty);
    std::uint64_t bit = square_bit(sq);
    pieceBB[pt.pColor] |= bit;
    pieceBB[pt.pType] |= bit;

    hash ^= zobrist_keys[(pt.pColor * 6 + (pt.pType - nPawn)) * 64 + sq];

    pieceTypes[sq] = pt;
}

void Board::remove_piece(int sq) {
    std::uint64_t bit = square_bit(sq);
    PieceType pt = pieceTypes[sq];

    pieceBB[pt.pColor] &= ~bit;
    pieceBB[pt.pType] &= ~bit;

    hash ^= zobrist_keys[(pt.pColor * 6 + (pt.pType - nPawn)) * 64 + sq];

    pieceTypes[sq] = {nEmpty, nEmpty};
}

void Board::move_piece(int from, int to) {
    PieceType pt = pieceTypes[from];

    put_piece(to, pt);
    remove_piece(from);
}

void Board::make_move(const Move& m) {
    enumPiece capturedPiece = pieceTypes[m.get_to()].pType;
    if (m.is_en_passant_cap()) capturedPiece = nPawn;
    moveStack.push_back(BoardState{m, (std::uint8_t)castlingRights, (std::uint8_t)enPassantSquare, (std::uint8_t)halfMove, hash, capturedPiece});

    if (enPassantSquare != noEnpassant) hash ^= zobrist_keys[ZOBRIST_EP + (enPassantSquare % 8)];  
    enPassantSquare = noEnpassant;   
    halfMove++;

    if (m.is_capture() || pieceTypes[m.get_from()].pType == nPawn) {
        halfMove = 0;
    }

    if (sideToMove == nBlack) fullMove++;

    int oldRights = castlingRights;
    castlingRights &= ~(castle_clear_mask[m.get_from()]);
    castlingRights &= ~(castle_clear_mask[m.get_to()]);
    int changed = oldRights ^ castlingRights;
    for (int i = 0; i < 4; i++) {
        if (changed & (1 << i)) hash ^= zobrist_keys[ZOBRIST_CASTLE + i];
    }

    if (m.is_double_push()) {
        move_piece(m.get_from(), m.get_to());
        enPassantSquare = m.get_to() + (sideToMove == nWhite ? 8 : -8);
    } else if (m.is_en_passant_cap()) {
        move_piece(m.get_from(), m.get_to());
        remove_piece(m.get_to() + (sideToMove == nWhite ? 8 : -8));
    } else if (m.is_king_castle()) {
        move_piece(m.get_from(), m.get_to());
        int rookFrom = m.get_from() + 3;
        int rookTo = m.get_to() - 1;
        move_piece(rookFrom, rookTo);
    } else if (m.is_queen_castle()) {
        move_piece(m.get_from(), m.get_to());
        int rookFrom = m.get_from() - 4;
        int rookTo = m.get_to() + 1;
        move_piece(rookFrom, rookTo);
    } else if (m.is_promotion()) {
        if (m.is_capture()) remove_piece(m.get_to());
        remove_piece(m.get_from());

        put_piece(m.get_to(), {(enumPiece)sideToMove, (enumPiece)(nKnight + m.get_promo_type())});
    } else if (m.is_capture()) {
        remove_piece(m.get_to());
        move_piece(m.get_from(), m.get_to());
    } else {
        move_piece(m.get_from(), m.get_to());
    }

    sideToMove ^= 1;
    hash ^= zobrist_keys[ZOBRIST_SIDE];
    if (enPassantSquare != noEnpassant) hash ^= zobrist_keys[ZOBRIST_EP + (enPassantSquare % 8)];
}

void Board::unmake_move() {
    assert(moveStack.size() > 0);

    BoardState state = moveStack[moveStack.size() - 1];
    Move m = state.move;
    moveStack.pop_back();

    sideToMove ^= 1;
    castlingRights = state.castlingRights;
    halfMove = state.halfMoveClock;
    enPassantSquare = state.enPassantSquare;

    if (sideToMove == nBlack) fullMove--;

    if (m.is_promotion()) {
        remove_piece(m.get_to());
        put_piece(m.get_from(), {(enumPiece)sideToMove, nPawn});    
    } else if (m.is_king_castle()) {
        move_piece(m.get_to(), m.get_from());
        int rookTo = m.get_from() + 3;
        int rookFrom = m.get_to() - 1;
        move_piece(rookFrom, rookTo);
    } else if (m.is_queen_castle()) {
        move_piece(m.get_to(), m.get_from());
        int rookTo = m.get_from() - 4;
        int rookFrom = m.get_to() + 1;
        move_piece(rookFrom, rookTo);
    } else {
        put_piece(m.get_from(), pieceTypes[m.get_to()]);
        remove_piece(m.get_to());
    }

    if (m.is_en_passant_cap()) {
        put_piece(m.get_to() + (sideToMove == nWhite ? 8 : -8), {(enumPiece)(sideToMove ^ 1), state.capturedPiece});
    } else if (state.capturedPiece != nEmpty) {
        put_piece(m.get_to(), {(enumPiece)(sideToMove ^ 1), state.capturedPiece});
    }

    hash = state.hash;
}

void Board::print_board() {
    for (int sq = a8; sq <= h1; sq++) {
        std::cout << char_at(sq) << ' ';
        if (sq % 8 == 7) std::cout << '\n';
    }
    // std::cout << sideToMove << '\n';
    // std::cout << castlingRights << '\n';
    // std::cout << enPassantSquare << '\n';
    // std::cout << halfMove << '\n';
    // std::cout << fullMove << '\n';
}