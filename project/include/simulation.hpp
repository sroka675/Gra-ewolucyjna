#ifndef INCLUDE_SIMULATION_HPP_
#define INCLUDE_SIMULATION_HPP_

#include "boardvariables.hpp"
#include "controller.hpp"
#include "definitions.hpp"

#include <cstddef>
#include <memory>
#include <utility>

#define ILOSC_TUR_NA_DZIEN 10
#define ILOSC_DNI_BEZ_MAX_GDY_KONIEC 25
#define MAX_DAYS 200
#define TOLERANCE_CECH 0.1f

class Symulacja {
public:
    Symulacja(
        const Plansza& plansza,
        std::unique_ptr<IStrategiaRuchu> strategia);
    Symulacja(
        const Plansza& plansza,
        const BoardVariables& board_variables,
        std::unique_ptr<IStrategiaRuchu> strategia);

    void dodajOrganizm(std::unique_ptr<Organizm> organizm);
    void wykonajTure();
    void nowyDzien();
    bool run();
    bool czyCechyWszystkichOrganizmowBliskieCelowi() const;

    std::size_t liczbaOrganizmow() const { return organizmy_.size(); }
    const ListaOrganizmow& getOrganizmy() const { return organizmy_; }
    const Plansza& getPlansza() const { return plansza_; }

private:
    Plansza plansza_;
    ListaOrganizmow organizmy_;
    SterownikOrganizmu sterownik_;
    std::size_t licznikTur_ = 0;
    std::size_t maxLiczbaOrganizmow_ = 0;
    std::size_t dniBezNowegoMaksimum_ = 0;
    bool nowyMaksimumWTrwajacymDniu_ = false;
    std::vector<Cechy> endcechy_;
};

#endif /* INCLUDE_SIMULATION_HPP_ */