#ifndef MOVE_HPP
#define MOVE_HPP

/*
Flags:
promotion, capture, special, special
0000 - quiet move
0001 - double pawn push
0010 - king castle
0011 - queen castle
0100 - capture
0101 - en passant capture
1000 - knight promotion
1001 - bishop promotion
1010 - rook promotion
1011 - queen promotion
1100 - knight promotion capture
1101 - bishop promotion capture
1110 - rook promotion capture
1111 - queen promotion capture

Castling:
1111
KQkq

*/

class Move {
protected:
    unsigned short mMove;
public:

    Move() : mMove(0) {}
    Move(unsigned int from, unsigned int to, unsigned int flags) {
        mMove = ((flags & 0xF) << 12) | ((from & 0x3F) << 6) | (to & 0x3F);
    }

    void operator=(Move a) { mMove = a.mMove; }

    unsigned int get_to() const { return mMove & 0x3F; }
    unsigned int get_from() const { return (mMove >> 6) & 0x3F; }
    unsigned int get_flags() const { return mMove >> 12; }
    unsigned int get_promo_type() const { return get_flags() & 0b0011; }

    void set_to(unsigned int to) { mMove = (mMove & ~0x3F) | (to & 0x3F); }
    void set_from(unsigned int from) { mMove = (mMove & ~(0xFC0)) | ((from & 0x3F) << 6); }
    void set_flags(unsigned int flags) { mMove = (mMove & ~0xF000) | ((flags & 0xF) << 12); }

    bool is_quiet() const { return get_flags() == 0x0000; }
    bool is_capture() const { return get_flags() & 0b0100; }
    bool is_promotion() const { return get_flags() & 0b1000; }
    bool is_double_push() const { return get_flags() == 0b0001; }
    bool is_en_passant_cap() const { return get_flags() == 0b0101; }
    bool is_king_castle() const { return get_flags() == 0b0010; }
    bool is_queen_castle() const { return get_flags() == 0b0011; }
};

#endif