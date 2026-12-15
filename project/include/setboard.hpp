#ifndef INCLUDE_SETBOARD_HPP_
#define INCLUDE_SETBOARD_HPP_

#include "boardvariables.hpp"
#include "simulation.hpp"

#include <memory>
#include <utility>

class SetBoard {
public:
    explicit SetBoard(const BoardVariables& board_variables);

    void ustawPole(const std::pair<int, int>& pozycja, int typ_pola);

    const Plansza& getPlansza() const { return plansza_; }
    const BoardVariables& getBoardVariables() const { return board_variables_; }

    std::unique_ptr<Symulacja> utworzSymulacje(int zasieg_widzenia = 10) const;

private:
    BoardVariables board_variables_;
    Plansza plansza_;
};

#endif /* INCLUDE_SETBOARD_HPP_ */
