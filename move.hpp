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

*/
class Move {
protected:
    unsigned short mMove;
public:

    Move(unsigned int from, unsigned int to, unsigned int flags) {
        mMove = ((flags & 0xF) << 12) | ((from & 0x3F) << 6) | (to & 0x3F);
    }

    void operator=(Move a) { mMove = a.mMove; }

    unsigned int get_to();
    unsigned int get_from();
    unsigned int get_flags();

    void set_to();
    void set_from();    
    void set_flags();

    bool is_capture();
    bool is_promotion();
};

#endif