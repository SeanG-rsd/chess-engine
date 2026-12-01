#include <cstdint>
#include <array>

#define NUM_PIECES 12

class Board {

    std::array<std::uint64_t, NUM_PIECES> bit_boards;

    Board() {
        
    }

    ~Board() {

    }

};