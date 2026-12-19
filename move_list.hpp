#ifndef MOVE_LIST_HPP
#define MOVE_LIST_HPP

#include "move.hpp"

struct MoveList {
    Move moves[256];
    int count = 0;
    void add(int from, int to, int flags) {
        moves[count++] = Move(from, to, flags);
    }
    void add(const Move& m) {
        moves[count++] = Move(m);
    }
};

#endif
