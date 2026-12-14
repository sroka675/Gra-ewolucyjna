#include "../include/movementcosts.hpp"

#define TEMP_COST(feature_index, tile_type) \
    [feature_index](const Cechy& cechy, const Pole& pole) { \
        const int actual_tile_type = pole.getTiletype(); \
        constexpr std::array<float, ILOSC_CECH> coefficients = \
            {0.25f, 0.5f, 1.0f, 2.0f}; \
        const std::size_t coefficient_index = \
            (feature_index + static_cast<std::size_t>(ILOSC_CECH) - \
             static_cast<std::size_t>(actual_tile_type)) % \
            static_cast<std::size_t>(ILOSC_CECH); \
        return coefficients[coefficient_index] * \
               cechy.getWektorCech()[feature_index]; \
    }

MovementCosts::MovementCosts() {
    for (std::size_t feature_index = 0;
         feature_index < static_cast<std::size_t>(ILOSC_CECH);
         ++feature_index) {
        for (std::size_t tile_type = 0;
             tile_type < static_cast<std::size_t>(ILOSC_TYPOW_POL);
             ++tile_type) {
            costs_[feature_index][tile_type] =
                TEMP_COST(feature_index, tile_type);
        }
    }
}

float MovementCosts::calculateCost(
    const Cechy& cechy,
    const Pole& pole) const {

    const int typ_pola = pole.getTiletype();
    float total_cost = 0.0f;
    for (std::size_t feature_index = 0;
         feature_index < static_cast<std::size_t>(ILOSC_CECH);
         ++feature_index) {
        total_cost += costs_[feature_index]
                            [static_cast<std::size_t>(typ_pola)](cechy, pole);
    }
    return BAZA_NA_RUCH * total_cost;
}

#undef TEMP_COST
