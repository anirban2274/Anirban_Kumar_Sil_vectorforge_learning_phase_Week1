#include "VectorEngine.h"
#include "DistanceMetric.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>

constexpr double EPSILON = 1e-5;

bool approx_equal(double a, double b, double eps = EPSILON) {
    return std::fabs(a - b) < eps;
}

void test_distance_metrics() {
    std::cout << "[Test] Running Distance Metrics Accuracy Tests...\n";
    std::vector<double> v1 = {1.0, 2.0, 3.0};
    std::vector<double> v2 = {4.0, 5.0, 6.0};

    EuclideanDistance l2;
    double l2_dist = l2.calculate(v1, v2);
    assert(approx_equal(l2_dist, std::sqrt(27.0)));

    CosineDistance cosine;
    double cos_dist = cosine.calculate(v1, v2);
    double expected_cos = 1.0 - (32.0 / (std::sqrt(14.0) * std::sqrt(77.0)));
    assert(approx_equal(cos_dist, expected_cos));

    DotProductDistance dot;
    double dot_dist = dot.calculate(v1, v2);
    assert(approx_equal(dot_dist, -32.0));

    std::cout << "  -> Distance Metrics PASS\n";
}

void test_top_k_search_ordering() {
    std::cout << "[Test] Running Top-K Search Ordering Tests (20+ vectors)...\n";
    std::string test_log = "test_search.log";
    std::remove(test_log.c_str());

    {
        VectorEngine engine(2, test_log, "l2");
        for (int i = 1; i <= 25; ++i) {
            engine.insert("vec_" + std::to_string(i), {static_cast<double>(i), 0.0});
        }
        std::vector<double> query = {0.0, 0.0};
        auto top3 = engine.search(query, 3);
        assert(top3.size() == 3);
        assert(top3[0].first == "vec_1");
        assert(top3[1].first == "vec_2");
        assert(top3[2].first == "vec_3");

        auto top5 = engine.search(query, 5);
        assert(top5.size() == 5);
        assert(top5[0].first == "vec_1");
        assert(top5[4].first == "vec_5");
    }

    std::remove(test_log.c_str());
    std::cout << "  -> Top-K Search Ordering PASS\n";
}

void test_update_and_delete() {
    std::cout << "[Test] Running Update & Delete Verification...\n";
    std::string test_log = "test_crud.log";
    std::remove(test_log.c_str());

    {
        VectorEngine engine(2, test_log, "l2");
        engine.insert("A", {1.0, 1.0});
        engine.insert("B", {10.0, 10.0});

        auto res1 = engine.search({0.0, 0.0}, 1);
        assert(res1[0].first == "A");

        engine.insert("A", {100.0, 100.0});
        auto res2 = engine.search({0.0, 0.0}, 1);
        assert(res2[0].first == "B");

        bool deleted = engine.remove("B");
        assert(deleted == true);
        auto res3 = engine.search({0.0, 0.0}, 1);
        assert(res3[0].first == "A");
    }

    std::remove(test_log.c_str());
    std::cout << "  -> Update & Delete PASS\n";
}

void test_edge_cases() {
    std::cout << "[Test] Running Edge Cases Tests...\n";
    std::string test_log = "test_edge.log";
    std::remove(test_log.c_str());

    {
        VectorEngine engine(2, test_log, "l2");

        auto res_empty = engine.search({1.0, 1.0}, 5);
        assert(res_empty.empty());

        engine.insert("V1", {1.0, 1.0});

        auto res_k0 = engine.search({1.0, 1.0}, 0);
        assert(res_k0.empty());

        auto res_k_large = engine.search({1.0, 1.0}, 100);
        assert(res_k_large.size() == 1);

        bool exception_thrown = false;
        try {
            engine.insert("V_BAD", {1.0, 2.0, 3.0});
        } catch (const std::invalid_argument&) {
            exception_thrown = true;
        }
        assert(exception_thrown);

        assert(engine.remove("NON_EXISTENT") == false);
    }

    std::remove(test_log.c_str());
    std::cout << "  -> Edge Cases PASS\n";
}

void test_persistence_recovery() {
    std::cout << "[Test] Running Persistence WAL Crash Recovery Test...\n";
    std::string test_log = "test_recovery.log";
    std::remove(test_log.c_str());

    {
        VectorEngine engine1(3, test_log, "l2");
        engine1.insert("v1", {1.0, 0.0, 0.0});
        engine1.insert("v2", {0.0, 1.0, 0.0});
        engine1.insert("v3", {0.0, 0.0, 1.0});
        engine1.insert("v4", {2.0, 2.0, 2.0});
        engine1.insert("v5", {5.0, 5.0, 5.0});

        engine1.remove("v2");
        engine1.remove("v4");
    }

    {
        VectorEngine engine2(3, test_log, "l2");
        size_t replayed = engine2.recover();
        assert(replayed == 7);
        assert(engine2.size() == 3);

        std::vector<double> query = {0.0, 0.0, 0.0};
        auto results = engine2.search(query, 5);

        assert(results.size() == 3);
        assert(results[0].first == "v1");
        assert(results[1].first == "v3");
        assert(results[2].first == "v5");
    }

    std::remove(test_log.c_str());
    std::cout << "  -> Persistence WAL Crash Recovery PASS\n";
}

int main() {
    std::cout << "\n========== Starting Mini-VectorForge Test Suite ==========\n\n";
    test_distance_metrics();
    test_top_k_search_ordering();
    test_update_and_delete();
    test_edge_cases();
    test_persistence_recovery();
    std::cout << "\nALL TESTS PASSED SUCCESSFULLY!\n";
    return 0;
}
