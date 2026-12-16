#include "gtest/gtest.h"

#include "../include/pathing.hpp"
#include <numeric>

TEST(PathingTest, test_shortestPath) {
    Plansza plansza(3, 3);
    plansza.setPoleType({2, 2}, 1);
    plansza.setCele({Pole(1)});
    Cechy cechy;
    Organizm organizm({0, 0}, cechy, plansza);
    int radius = 2;

    std::vector<int> expected_path = {0, 0, 1, 1, 2, 2};
    std::vector<int> result_path = shortestPath(
        plansza,
        organizm,
        radius);
    ASSERT_EQ(result_path.size(), expected_path.size());
    for (size_t i = 0; i < expected_path.size(); ++i) {
        ASSERT_EQ(result_path[i], expected_path[i]);
    }
}

TEST(PathingTest, PathKeepsCoordinatePairsForNonOriginStart) {
    Plansza plansza(4, 4);
    plansza.setPoleType({3, 1}, 1);
    plansza.setCele({Pole(1)});
    Cechy cechy;
    Organizm organizm({1, 2}, cechy, plansza);

    const std::vector<int> path = shortestPath(plansza, organizm, 4);

    ASSERT_GE(path.size(), 4U);
    EXPECT_EQ(path[0], 1);
    EXPECT_EQ(path[1], 2);
    EXPECT_EQ(path[path.size() - 2U], 3);
    EXPECT_EQ(path[path.size() - 1U], 1);
}
