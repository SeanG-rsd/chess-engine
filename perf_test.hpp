#ifndef PERF_TEST_HPP
#define PERF_TEST_HPP

class PerfTest {
public:
    PerfTest() {}

    void run();
    void run_test(const std::string& name, const std::string& fen, int depth, int expected);

    long perft(Board& b, int depth);

    void test_start_position();
    void test_kiwipete();
    void test_mirror();
    void test_endgame();
    void test_catch();
};

#endif