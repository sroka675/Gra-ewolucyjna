#ifndef INCLUDE_CONTROLLER_HPP_
#define INCLUDE_CONTROLLER_HPP_

#include "definitions.hpp"
#include <memory>
#include <utility>
#include <vector>

class IStrategiaRuchu {
public:
    virtual ~IStrategiaRuchu() = default;
    virtual float obliczKosztPola(const Organizm& organizm, const Pole& pole) const = 0;
    virtual std::pair<int, int> wyznaczNastepnyKrok(
        const Organizm& organizm,
        const Plansza& plansza,
        const std::pair<int, int>& cel) const = 0;
};

class StrategiaNajkrotszejDrogi : public IStrategiaRuchu {
public:
    explicit StrategiaNajkrotszejDrogi(int zasieg_widzenia = 10);

    float obliczKosztPola(const Organizm& organizm, const Pole& pole) const override;
    std::pair<int, int> wyznaczNastepnyKrok(
        const Organizm& organizm,
        const Plansza& plansza,
        const std::pair<int, int>& cel) const override;

private:
    int zasieg_widzenia_;
};

class SterownikOrganizmu {
public:
    explicit SterownikOrganizmu(std::unique_ptr<IStrategiaRuchu> strategia);

    void zmienStrategie(std::unique_ptr<IStrategiaRuchu> nowa_strategia);
    bool zrobRuch(Organizm& organizm, const Plansza& plansza, const std::pair<int, int>& cel) const;

private:
    std::unique_ptr<IStrategiaRuchu> strategia_;
};

#endif /* INCLUDE_CONTROLLER_HPP_ */