#ifndef INCLUDE_MOVEMENTCOSTS_HPP_
#define INCLUDE_MOVEMENTCOSTS_HPP_

#include "definitions.hpp"

#include <array>
#include <functional>

#define BAZA_NA_RUCH 0.08f

class MovementCosts {
public:
    using CostFunction = std::function<float(const Cechy&, const Pole&)>;
    using CostMatrix =
        std::array<std::array<CostFunction, ILOSC_TYPOW_POL>, ILOSC_CECH>;

    MovementCosts();

    float calculateCost(
        const Cechy& cechy,
        const Pole& pole) const;

    const CostMatrix& getMatrix() const { return costs_; }

private:
    CostMatrix costs_;
};

#endif /* INCLUDE_MOVEMENTCOSTS_HPP_ */
