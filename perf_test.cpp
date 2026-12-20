#include "board.hpp"
#include "move_generator.hpp"
#include "move_list.hpp"
#include "perf_test.hpp"

#include <cassert>
#include <iostream>
#include <chrono>

void PerfTest::run() {
    auto start = std::chrono::steady_clock::now();

    test_start_position();
    test_kiwipete();
    test_endgame();
    test_mirror();
    test_catch();

    auto end = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);

    std::cout << "Elapsed: " << ms.count() << " ms (" 
              << us.count() << " us, " 
              << ns.count() << " ns)\n";
}

void PerfTest::run_test(const std::string& name, const std::string& fen, int depth, int expected) {
    Board b = Board(fen);
    long nodes = perft(b, depth);

    if (nodes != expected) {
        std::cerr << "FAILED [" << name << "] at depth " << depth 
                  << ": expected " << expected << ", got " << nodes << "\n";
    }

    assert(nodes == expected && "Perft node count mismatch!");
}

long PerfTest::perft(Board& b, int depth) {
    if (depth == 0) return 1;

    MoveList psuedo;
    movegen::generate_psuedo_legal(b, psuedo);

    long node = 0;

    for (int i = 0; i < psuedo.count; i++) {
        b.make_move(psuedo.moves[i]);
        assert(b.hash == b.compute_hash() && "Incorrect hash");
        if (!movegen::is_in_check(b, b.sideToMove ^ 1)) {
            node += perft(b, depth - 1);
        }
        b.unmake_move();
        assert(b.hash == b.compute_hash() && "Incorrect hash");
    }

    return node;
}

void PerfTest::test_start_position() {
    std::string fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    std::string name = "start_pos";

    run_test(name, fen, 1, 20);
    run_test(name, fen, 2, 400);
    run_test(name, fen, 3, 8902);
    run_test(name, fen, 4, 197281);
    run_test(name, fen, 5, 4865609);
}

void PerfTest::test_kiwipete() {
    std::string fen = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - ";
    std::string name = "kiwipete";

    run_test(name, fen, 1, 48);
    run_test(name, fen, 2, 2039);
    run_test(name, fen, 3, 97862);
    run_test(name, fen, 4, 4085603);
}

void PerfTest::test_endgame() {
    std::string fen = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1 ";
    std::string name = "endgame";

    run_test(name, fen, 1, 14);
    run_test(name, fen, 2, 191);
    run_test(name, fen, 3, 2812);
    run_test(name, fen, 4, 43238);
    run_test(name, fen, 5, 674624);
    run_test(name, fen, 6, 11030083);
}

void PerfTest::test_mirror() {
    std::string fen = "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1";
    std::string name = "mirror";

    run_test(name, fen, 1, 6);
    run_test(name, fen, 2, 264);
    run_test(name, fen, 3, 9467);
    run_test(name, fen, 4, 422333);
    run_test(name, fen, 5, 15833292);

    std::string mirror = "r2q1rk1/pP1p2pp/Q4n2/bbp1p3/Np6/1B3NBn/pPPP1PPP/R3K2R b KQ - 0 1";
    run_test(name, mirror, 1, 6);
    run_test(name, mirror, 2, 264);
    run_test(name, mirror, 3, 9467);
    run_test(name, mirror, 4, 422333);
    run_test(name, mirror, 5, 15833292);
}

void PerfTest::test_catch() {
    std::string fen = "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8";
    std::string name = "catch";

    run_test(name, fen, 1, 44);
    run_test(name, fen, 2, 1486);
    run_test(name, fen, 3, 62379);
    run_test(name, fen, 4, 2103487);
    run_test(name, fen, 5, 89941194);
}