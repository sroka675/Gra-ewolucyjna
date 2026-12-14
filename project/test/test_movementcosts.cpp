#include "gtest/gtest.h"

#include "movementcosts.hpp"

TEST(MovementCostsTest, MatrixContainsOneCostFunctionPerTraitAndTileType) {
    const MovementCosts movement_costs;
    const auto& matrix = movement_costs.getMatrix();

    ASSERT_EQ(matrix.size(), static_cast<std::size_t>(ILOSC_CECH));
    for (const auto& row : matrix) {
        EXPECT_EQ(row.size(), static_cast<std::size_t>(ILOSC_TYPOW_POL));
        for (const auto& cost : row) {
            EXPECT_TRUE(static_cast<bool>(cost));
        }
    }
}

TEST(MovementCostsTest, CostUsesAllTraitsAndTileSpecificWeights) {
    MovementCosts movement_costs;
    Cechy cechy;
    cechy.setCecha(0, 1.0f);
    cechy.setCecha(1, 0.0f);
    cechy.setCecha(2, 0.0f);
    cechy.setCecha(3, 0.0f);

    EXPECT_FLOAT_EQ(movement_costs.calculateCost(cechy, Pole(0)), 0.02f);
    EXPECT_FLOAT_EQ(movement_costs.calculateCost(cechy, Pole(1)), 0.16f);
    EXPECT_FLOAT_EQ(movement_costs.calculateCost(cechy, Pole(2)), 0.08f);
    EXPECT_FLOAT_EQ(movement_costs.calculateCost(cechy, Pole(3)), 0.04f);
}

TEST(MovementCostsTest, RejectsInvalidTileType) {
    MovementCosts movement_costs;
    Cechy cechy;

    EXPECT_THROW(
        movement_costs.calculateCost(cechy, Pole(ILOSC_TYPOW_POL)),
        std::out_of_range);
}
