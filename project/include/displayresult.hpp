#ifndef INCLUDE_DISPLAYRESULT_HPP_
#define INCLUDE_DISPLAYRESULT_HPP_

#include "boardvariables.hpp"
#include "simulation.hpp"

#include <cstddef>

struct SimulationStats {
    bool sukces = false;
    std::size_t liczba_organizmow = 0;
    float srednia_odleglosc_od_celu = 0.0f;
    Cechy sredni_wektor_koncowy;
};

class DisplayResult {
public:
    DisplayResult(
        const Symulacja& symulacja,
        const BoardVariables& board_variables);

    const SimulationStats& getStatystyki() const { return statystyki_; }

private:
    SimulationStats statystyki_;
};

#endif /* INCLUDE_DISPLAYRESULT_HPP_ */
