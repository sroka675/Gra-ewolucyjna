#ifndef INCLUDE_CONTROLLER_HPP_
#define INCLUDE_CONTROLLER_HPP_

#include "definitions.hpp"
#include "movementcosts.hpp"
#include <memory>
#include <utility>
#include <vector>

class IStrategiaRuchu {
public:
    virtual ~IStrategiaRuchu() = default;
    virtual float obliczKosztPola(const Organizm& organizm, const Pole& pole) const = 0;
    virtual std::vector<int> wyznaczSciezke(
        const Organizm& organizm,
        const Plansza& plansza) const = 0;
    virtual std::pair<int, int> wyznaczNastepnyKrok(
        const Organizm& organizm,
        const Plansza& plansza) const = 0;
};

class StrategiaNajkrotszejDrogi : public IStrategiaRuchu {
public:
    explicit StrategiaNajkrotszejDrogi(int zasieg_widzenia = 10);

    float obliczKosztPola(const Organizm& organizm, const Pole& pole) const override;
    std::vector<int> wyznaczSciezke(
        const Organizm& organizm,
        const Plansza& plansza) const override;
    std::pair<int, int> wyznaczNastepnyKrok(
        const Organizm& organizm,
        const Plansza& plansza) const override;

private:
    int zasieg_widzenia_;
    MovementCosts movement_costs_;
};

class SterownikOrganizmu {
public:
    explicit SterownikOrganizmu(std::unique_ptr<IStrategiaRuchu> strategia);

    void zmienStrategie(std::unique_ptr<IStrategiaRuchu> nowa_strategia);
    bool zrobRuch(Organizm& organizm, const Plansza& plansza) const;

private:
    std::unique_ptr<IStrategiaRuchu> strategia_;
};

#endif /* INCLUDE_CONTROLLER_HPP_ */