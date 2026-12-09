#include "gtest/gtest.h"

#include "../include/pathing.hpp"
#include <numeric>

TEST(PathingTest, test_shortestPath) {
    std::vector<std::vector<float>> G = {
        {1.0f, 1.0f, 1.0f},
        {2.0f, 3.0f, 1.0f},
        {1.0f, 1.0f, 1.0f}
    };

    int position_x = 0;
    int position_y = 0;
    int radius = 2;
    int goal_x = 2;
    int goal_y = 2;

    std::vector<int> expected_path = {0, 0, 1, 0, 2, 1, 2, 2};
    std::vector<int> result_path = shortestPath(G, position_x, position_y, radius, goal_x, goal_y);
    ASSERT_EQ(result_path.size(), expected_path.size());
    for (size_t i = 0; i < expected_path.size(); ++i) {
        ASSERT_EQ(result_path[i], expected_path[i]);
    }
}
