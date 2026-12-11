#ifndef INCLUDE_SIMULATION_HPP_
#define INCLUDE_SIMULATION_HPP_

#include "controller.hpp"
#include "definitions.hpp"

#include <cstddef>
#include <memory>
#include <utility>

class Symulacja {
public:
    Symulacja(
        const Plansza& plansza,
        std::unique_ptr<IStrategiaRuchu> strategia,
        const std::pair<int, int>& cel);

    void dodajOrganizm(std::unique_ptr<Organizm> organizm);
    void wykonajTure(unsigned int seed = 42);

    std::size_t liczbaOrganizmow() const { return organizmy_.size(); }
    const ListaOrganizmow& getOrganizmy() const { return organizmy_; }
    const Plansza& getPlansza() const { return plansza_; }

private:
    Plansza plansza_;
    ListaOrganizmow organizmy_;
    SterownikOrganizmu sterownik_;
    std::pair<int, int> cel_;
};

#endif /* INCLUDE_SIMULATION_HPP_ */