#include "board.hpp"
#include "move_generator.hpp"
#include "chess_types.hpp"

#include <string>
#include <iostream>

int get_user_move(const MoveList& moveList) {
    movegen::print_move_list(moveList);
    std::cout << "\n : ";
    std::string input;
    std::cin >> input;
    std::cout << "your choice: " << input << std::endl;

    if (input.length() < 4 || input.length() > 5) return -1;
    int fromFile;
    if (input[0] < 'a' || input[0] > 'h') return -1;
    fromFile = input[0] - 'a';
    int fromSquare;
    if (input[1] < '1' || input[1] > '8') return -1;
    fromSquare = 63 - ((input[1] - '1') * 8 + (7 - fromFile));
    int toFile;
    if (input[2] < 'a' || input[2] > 'h') return -1;
    toFile = input[2] - 'a';
    int toSquare;
    if (input[3] < '1' || input[3] > '8') return -1;
    toSquare = 63 - ((input[3] - '1') * 8 + (7 - toFile));

    for (int i = 0; i < moveList.count; i++) {
        if (moveList.moves[i].get_from() != fromSquare) continue;
        if (moveList.moves[i].get_to() != toSquare) continue;

        return i;
    }

    return -1;
}

int main() {
    std::string state = "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2";
    // Board board = Board(state);
    Board board = Board();
    
    while (1) {
        board.print_board();
        MoveList list;
        movegen::generate_psuedo_legal(board, list);
        
        int move = -1;
        while (move == -1) {
            move = get_user_move(list);
            if (move == -1) {
                std::cout << "invalid move...\n";
            }
        }

        board.make_move(list.moves[move]);
    }

    return 0;
}