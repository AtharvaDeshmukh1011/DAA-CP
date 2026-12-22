#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <vector>
#include "../include/tsp_types.hpp"
#include "../include/instance_generator.hpp"
#include "../include/lower_bound.hpp"
#include "../include/step_emitter.hpp"
#include "../include/exact/brute_force.hpp"
#include "../include/exact/held_karp.hpp"
#include "../include/approx/nearest_neighbor.hpp"
#include "../include/approx/greedy_edge.hpp"

namespace {

bool is_valid_cycle(const std::vector<int>& order, int n) {
    if (n == 0) return order.empty();
    if (static_cast<int>(order.size()) != n) return false;
    std::vector<bool> seen(n, false);
    for (int city : order) {
        if (city < 0 || city >= n || seen[city]) return false;
        seen[city] = true;
    }
    return true;
}

bool nearly_equal(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps * std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
}

template <typename Fn>
auto run_quiet(Fn&& fn) {
    std::ostringstream discard;
    std::streambuf* old = std::cout.rdbuf(discard.rdbuf());
    auto result = fn();
    std::cout.rdbuf(old);
    return result;
}

int failures = 0;

void check(bool condition, const std::string& label) {
    if (condition) {
        std::cout << "[PASS] " << label << '\n';
    } else {
        std::cout << "[FAIL] " << label << '\n';
        ++failures;
    }
}

}

int main() {

    for (int n : {1, 2, 3}) {
        auto pts = generate_random_instance(n, 42);
        Instance inst(pts);

        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });

        check(is_valid_cycle(bf.order, n), "brute_force valid cycle, n=" + std::to_string(n));
        check(is_valid_cycle(hk.order, n), "held_karp valid cycle, n=" + std::to_string(n));
        check(is_valid_cycle(nn.order, n), "nearest_neighbor valid cycle, n=" + std::to_string(n));
        check(is_valid_cycle(ge.order, n), "greedy_edge valid cycle, n=" + std::to_string(n));

        if (n >= 2) {
            check(nearly_equal(bf.length, hk.length),
                  "brute_force == held_karp length, n=" + std::to_string(n));
        }
    }

    for (unsigned seed = 1; seed <= 8; ++seed) {
        int n = 5 + static_cast<int>(seed % 4);
        auto pts = generate_random_instance(n, seed * 1000);
        Instance inst(pts);

        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });

        check(nearly_equal(bf.length, hk.length),
              "brute_force == held_karp length, seed=" + std::to_string(seed) +
              " n=" + std::to_string(n));
        check(is_valid_cycle(bf.order, n) && is_valid_cycle(hk.order, n),
              "valid cycles from exact algorithms, seed=" + std::to_string(seed));
    }

    for (int n : {10, 25, 60}) {
        auto pts = generate_random_instance(n, 7);
        Instance inst(pts);

        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });

        check(is_valid_cycle(nn.order, n), "nearest_neighbor valid cycle, n=" + std::to_string(n));
        check(is_valid_cycle(ge.order, n), "greedy_edge valid cycle, n=" + std::to_string(n));
        check(nn.length > 0.0 && ge.length > 0.0,
              "positive tour length, n=" + std::to_string(n));
    }

    {
        std::vector<Point> square = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        Instance inst(square);
        check(nearly_equal(tour_length(inst, {0, 1, 2, 3}), 40.0),
              "tour_length of 10x10 square is 40");
    }

    {
        auto pts = generate_random_instance(12, 99);
        Instance inst(pts);
        bool symmetric = true;
        for (int i = 0; i < inst.size(); ++i) {
            if (inst.dist(i, i) != 0.0) symmetric = false;
            for (int j = 0; j < inst.size(); ++j) {
                if (inst.dist(i, j) != inst.dist(j, i)) symmetric = false;
            }
        }
        check(symmetric, "distance matrix is symmetric with zero diagonal");
    }

    {
        auto a = generate_random_instance(20, 123);
        auto b = generate_random_instance(20, 123);
        bool same = true;
        for (size_t i = 0; i < a.size(); ++i) {
            if (a[i].x != b[i].x || a[i].y != b[i].y) same = false;
        }
        check(same, "generator is deterministic for a fixed seed");
    }

    {
        const double box = 250.0;
        auto pts = generate_random_instance(100, 5, box);
        bool inside = true;
        for (const auto& p : pts) {
            if (p.x < 0.0 || p.x > box || p.y < 0.0 || p.y > box) inside = false;
        }
        check(inside, "generated points stay inside the box");
    }

    for (unsigned seed = 11; seed <= 15; ++seed) {
        auto pts = generate_random_instance(8, seed);
        Instance inst(pts);
        Tour opt = run_quiet([&] { return solve_held_karp(inst); });
        check(mst_lower_bound(inst) <= opt.length + 1e-9,
              "MST lower bound <= optimal, seed=" + std::to_string(seed));
    }

    for (unsigned seed = 21; seed <= 25; ++seed) {
        auto pts = generate_random_instance(9, seed);
        Instance inst(pts);
        Tour opt = run_quiet([&] { return solve_held_karp(inst); });
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(nn.length + 1e-9 >= opt.length && ge.length + 1e-9 >= opt.length,
              "approximate tours are never shorter than optimal, seed=" + std::to_string(seed));
    }

    {
        auto pts = generate_random_instance(15, 77);
        Instance inst(pts);
        bool all_valid = true;
        for (int s = 0; s < inst.size(); ++s) {
            Tour t = run_quiet([&] { return solve_nearest_neighbor(inst, s); });
            if (!is_valid_cycle(t.order, inst.size()) || t.order.front() != s) all_valid = false;
        }
        check(all_valid, "nearest_neighbor gives a valid tour from every start city");
    }

    {
        Instance inst(std::vector<Point>{});
        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        check(bf.order.empty() && nn.order.empty() && bf.length == 0.0 && nn.length == 0.0,
              "empty instance gives an empty tour");
    }

    {
        std::vector<Point> line = {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}};
        Instance inst(line);
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        check(nearly_equal(hk.length, 10.0), "collinear cities: optimal tour is twice the span");
    }

    {
        auto pts = generate_random_instance(7, 314);
        Instance inst(pts);
        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        check(!bf.order.empty() && bf.order.front() == 0, "brute_force tour starts at city 0");
    }

    {
        auto pts = generate_random_instance(10, 271);
        Instance inst(pts);
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        check(!hk.order.empty() && hk.order.front() == 0, "held_karp tour starts at city 0");
    }

    {
        Instance one(std::vector<Point>{{3, 4}});
        Instance two(std::vector<Point>{{0, 0}, {3, 4}});
        check(mst_lower_bound(one) == 0.0, "MST lower bound of one city is 0");
        check(nearly_equal(mst_lower_bound(two), 5.0), "MST lower bound of two cities is their distance");
    }

    {
        std::vector<Point> dup = {{5, 5}, {5, 5}, {5, 5}, {5, 5}};
        Instance inst(dup);
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(is_valid_cycle(hk.order, 4) && is_valid_cycle(ge.order, 4) &&
              hk.length == 0.0 && ge.length == 0.0,
              "cities at the same spot give a zero-length tour");
    }

    {
        auto pts = generate_random_instance(9, 2024);
        Instance inst(pts);
        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        bool consistent = true;
        for (const Tour* t : {&bf, &hk, &nn, &ge}) {
            if (!nearly_equal(t->length, tour_length(inst, t->order))) consistent = false;
        }
        check(consistent, "reported length matches the length of the returned order");
    }

    {
        std::vector<Point> square = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        Instance inst(square);
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(nearly_equal(nn.length, 40.0) && nearly_equal(ge.length, 40.0),
              "approximate algorithms find the optimal tour of a square");
    }

    {
        check(generate_random_instance(0, 1).empty() && generate_random_instance(-3, 1).empty(),
              "generator returns no points for n <= 0");
    }

    {
        Instance inst(std::vector<Point>{{0, 0}, {6, 8}});
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        check(nearly_equal(hk.length, 20.0), "two cities: tour is there and back");
    }

    {
        auto pts = generate_random_instance(60, 8);
        Instance inst(pts);
        double lb = mst_lower_bound(inst);
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(lb > 0.0 && nn.length >= lb && ge.length >= lb,
              "approximate tours on 60 cities are above the MST lower bound");
    }

    {
        std::vector<Point> grid;
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c) grid.push_back({c * 10.0, r * 10.0});
        Instance inst(grid);
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(is_valid_cycle(ge.order, 16), "greedy_edge handles many equal-length edges");
    }

    check(json_escape("a\"b\\c\nd") == "a\\\"b\\\\c\\nd", "json_escape handles quotes, backslashes and newlines");

    {
        auto pts = generate_random_instance(5, 3);
        Instance inst(pts);
        Tour a = run_quiet([&] { return solve_nearest_neighbor(inst, -1); });
        Tour b = run_quiet([&] { return solve_nearest_neighbor(inst, 5); });
        check(a.order.empty() && b.order.empty(), "nearest_neighbor rejects an out-of-range start city");
    }

    {
        auto pts = generate_random_instance(9, 9009);
        Instance inst(pts);
        Tour bf = run_quiet([&] { return solve_brute_force(inst); });
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        check(nearly_equal(bf.length, hk.length), "brute_force == held_karp length, n=9");
    }

    {
        auto pts = generate_random_instance(8, 55);
        Instance inst(pts);
        std::vector<int> order = {0, 1, 2, 3, 4, 5, 6, 7};
        std::vector<int> rotated = {3, 4, 5, 6, 7, 0, 1, 2};
        std::vector<int> reversed = {7, 6, 5, 4, 3, 2, 1, 0};
        double base = tour_length(inst, order);
        check(nearly_equal(base, tour_length(inst, rotated)) &&
              nearly_equal(base, tour_length(inst, reversed)),
              "tour_length is the same after rotating or reversing the order");
    }

    {
        std::vector<Point> pts = {{-10, -10}, {10, -10}, {10, 10}, {-10, 10}};
        Instance inst(pts);
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        check(nearly_equal(hk.length, 80.0), "negative coordinates work");
    }

    {
        Instance big(generate_random_instance(31, 1));
        Tour hk = run_quiet([&] { return solve_held_karp(big); });
        check(hk.order.empty(), "held_karp returns an empty tour above 30 cities");
    }

    {
        std::vector<Point> line = {{0, 0}, {7, 0}, {2, 0}, {9, 0}, {4, 0}};
        Instance inst(line);
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(nearly_equal(ge.length, 18.0), "greedy_edge finds the optimal tour on a line");
    }

    {
        std::vector<Point> line = {{0, 0}, {1, 0}, {3, 0}, {6, 0}, {10, 0}};
        Instance inst(line);
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        check(nearly_equal(nn.length, 20.0), "nearest_neighbor from one end of a line is optimal");
    }

    {
        std::vector<Point> square = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        check(nearly_equal(mst_lower_bound(Instance(square)), 30.0), "MST lower bound of a square is 3 sides");
    }

    {
        Instance tri(std::vector<Point>{{0, 0}, {3, 0}, {0, 4}});
        Tour ge = run_quiet([&] { return solve_greedy_edge(tri); });
        check(nearly_equal(ge.length, 12.0), "greedy_edge tour of a 3-4-5 triangle is its perimeter");
    }

    {
        Instance one(std::vector<Point>{{2, 2}});
        Tour hk = run_quiet([&] { return solve_held_karp(one); });
        check(hk.order == std::vector<int>{0} && hk.length == 0.0, "held_karp on one city");
    }

    {
        Instance two(std::vector<Point>{{0, 0}, {0, 5}});
        Tour ge = run_quiet([&] { return solve_greedy_edge(two); });
        check(is_valid_cycle(ge.order, 2) && nearly_equal(ge.length, 10.0), "greedy_edge on two cities");
    }

    {
        auto pts = generate_random_instance(10, 404);
        auto moved = pts;
        for (auto& p : moved) { p.x += 500.0; p.y -= 250.0; }
        check(nearly_equal(mst_lower_bound(Instance(pts)), mst_lower_bound(Instance(moved))),
              "MST lower bound does not change when cities are shifted");
    }

    {
        auto pts = generate_random_instance(8, 808);
        auto scaled = pts;
        for (auto& p : scaled) { p.x *= 3.0; p.y *= 3.0; }
        Tour a = run_quiet([&] { return solve_held_karp(Instance(pts)); });
        Tour b = run_quiet([&] { return solve_held_karp(Instance(scaled)); });
        check(nearly_equal(b.length, 3.0 * a.length), "scaling the map by 3 scales the optimal tour by 3");
    }

    {
        std::vector<Point> square = {{0, 0}, {10, 0}, {10, 10}, {0, 10}};
        Instance inst(square);
        bool all_optimal = true;
        for (int s = 0; s < 4; ++s) {
            Tour t = run_quiet([&] { return solve_nearest_neighbor(inst, s); });
            if (!nearly_equal(t.length, 40.0)) all_optimal = false;
        }
        check(all_optimal, "nearest_neighbor finds the square from every corner");
    }

    check(json_escape(std::string("a\tb\x01")) == "a\\tb ", "json_escape handles tabs and control characters");

    {
        std::ostringstream out;
        std::streambuf* old = std::cout.rdbuf(out.rdbuf());
        solve_nearest_neighbor(Instance(generate_random_instance(6, 61)));
        std::cout.rdbuf(old);
        int lines = 0;
        for (char c : out.str()) if (c == '\n') ++lines;
        check(lines == 5, "nearest_neighbor prints one step per city after the first");
    }

    {
        Instance tri(std::vector<Point>{{0, 0}, {3, 0}, {0, 4}});
        Tour bf = run_quiet([&] { return solve_brute_force(tri); });
        check(nearly_equal(bf.length, 12.0), "brute_force tour of a 3-4-5 triangle is its perimeter");
    }

    {
        Instance inst(std::vector<Point>{{1, 1}, {4, 5}});
        check(inst.dist(0, 1) == 5.0, "distance between (1,1) and (4,5) is exactly 5");
    }

    {
        Instance inst(generate_random_instance(12, 1212));
        Tour hk = run_quiet([&] { return solve_held_karp(inst); });
        Tour nn = run_quiet([&] { return solve_nearest_neighbor(inst); });
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(hk.length <= nn.length + 1e-9 && hk.length <= ge.length + 1e-9 &&
              mst_lower_bound(inst) <= hk.length + 1e-9,
              "on 12 cities: lower bound <= Held-Karp <= both approximations");
    }

    {
        std::ostringstream out;
        std::streambuf* old = std::cout.rdbuf(out.rdbuf());
        solve_brute_force(Instance(generate_random_instance(6, 66)));
        std::cout.rdbuf(old);
        int lines = 0;
        for (char c : out.str()) if (c == '\n') ++lines;
        check(lines == 120, "brute_force tries (n-1)! = 120 orders for 6 cities");
    }

    {
        std::ostringstream out;
        std::streambuf* old = std::cout.rdbuf(out.rdbuf());
        solve_greedy_edge(Instance(generate_random_instance(8, 88)));
        std::cout.rdbuf(old);
        int lines = 0;
        for (char c : out.str()) if (c == '\n') ++lines;
        check(lines >= 8 && lines <= 28, "greedy_edge looks at between n and n(n-1)/2 edges");
    }

    {
        std::ostringstream out;
        std::streambuf* old = std::cout.rdbuf(out.rdbuf());
        solve_brute_force(Instance(generate_random_instance(5, 55)));
        std::cout.rdbuf(old);
        bool last_flag_ok = out.str().find("\"improved\":true") != std::string::npos;
        check(last_flag_ok, "brute_force reports at least one improvement");
    }

    {
        Instance rect(std::vector<Point>{{0, 0}, {2, 0}, {2, 1}, {0, 1}});
        Tour hk = run_quiet([&] { return solve_held_karp(rect); });
        check(nearly_equal(hk.length, 6.0), "held_karp tour of a 2x1 rectangle is 6");
    }

    {
        Instance inst(generate_random_instance(4, 4));
        check(tour_length(inst, {}) == 0.0 && tour_length(inst, {2}) == 0.0,
              "tour_length of an empty or one-city order is 0");
    }

    {
        auto a = generate_random_instance(10, 1);
        auto b = generate_random_instance(10, 2);
        bool differ = false;
        for (size_t i = 0; i < a.size(); ++i) if (a[i].x != b[i].x) differ = true;
        check(differ, "different seeds give different maps");
    }

    {
        Instance inst(generate_random_instance(20, 2020));
        Tour ge = run_quiet([&] { return solve_greedy_edge(inst); });
        check(!ge.order.empty() && ge.order.front() == 0, "greedy_edge tour starts at city 0");
    }

    {
        std::vector<Point> line = {{0, 0}, {2, 0}, {5, 0}, {9, 0}};
        check(nearly_equal(mst_lower_bound(Instance(line)), 9.0), "MST lower bound of a line is its span");
    }

    {
        Instance inst(generate_random_instance(10, 1010));
        Tour a = run_quiet([&] { return solve_held_karp(inst); });
        Tour b = run_quiet([&] { return solve_held_karp(inst); });
        check(a.order == b.order && a.length == b.length, "held_karp gives the same tour on repeat runs");
    }

    {
        Instance inst(generate_random_instance(30, 3030));
        Tour a = run_quiet([&] { return solve_greedy_edge(inst); });
        Tour b = run_quiet([&] { return solve_greedy_edge(inst); });
        check(a.order == b.order, "greedy_edge gives the same tour on repeat runs");
    }

    {
        Instance sq(std::vector<Point>{{0, 0}, {10, 0}, {10, 10}, {0, 10}});
        Tour bf = run_quiet([&] { return solve_brute_force(sq); });
        check(nearly_equal(bf.length, 40.0), "brute_force tour of a 10x10 square is 40");
    }

    {
        Instance line(std::vector<Point>{{0, 0}, {4, 0}, {9, 0}});
        Tour hk = run_quiet([&] { return solve_held_karp(line); });
        check(nearly_equal(hk.length, 18.0), "held_karp on three cities in a line");
    }

    check(json_escape("") == "", "json_escape of an empty string is empty");

    check(json_escape("held_karp 20") == "held_karp 20", "json_escape leaves plain text unchanged");

    {
        Instance inst(std::vector<Point>{{0, 0}, {0, 7}});
        check(nearly_equal(tour_length(inst, {0, 1}), 14.0), "a two-city tour goes there and back");
    }

    {
        Instance inst(generate_random_instance(13, 13));
        check(inst.size() == 13, "Instance size matches the number of points");
    }

    check(generate_random_instance(37, 9).size() == 37, "generator returns exactly n points");

    {
        auto pts = generate_random_instance(5, 50);
        Instance inst(pts);
        bool match = true;
        for (int i = 0; i < 5; ++i)
            if (inst.point(i).x != pts[i].x || inst.point(i).y != pts[i].y) match = false;
        check(match, "Instance keeps the points it was given");
    }

    std::cout << '\n';
    if (failures == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    std::cout << failures << " test(s) failed.\n";
    return 1;
}
