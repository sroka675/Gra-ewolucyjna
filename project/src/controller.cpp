#include "controller.hpp"
#include "pathing.hpp"
#include "assureconditions.hpp"

#include <cstddef>
#include <stdexcept>

StrategiaNajkrotszejDrogi::StrategiaNajkrotszejDrogi(int zasieg_widzenia)
    : zasieg_widzenia_(zasieg_widzenia) {
    assureconditions::assureStrategiaZasieg(zasieg_widzenia_);
}

float StrategiaNajkrotszejDrogi::obliczKosztPola(const Organizm& organizm, const Pole& pole) const {
    return movement_costs_.calculateCost(organizm.getCechy(), pole);
}

std::pair<int, int> StrategiaNajkrotszejDrogi::wyznaczNastepnyKrok(
    const Organizm& organizm,
    const Plansza& plansza) const {

    const std::vector<int> sciezka = wyznaczSciezke(organizm, plansza);
    if (!assureconditions::assureSterownikSciezkaMaKrok(sciezka.size())) {
        const auto& pozycja = organizm.getPozycja();
        return {pozycja.first, pozycja.second};
    }

    // shortestPath zwraca pary (x, y).
    const int nastepny_x = sciezka[2];
    const int nastepny_y = sciezka[3];
    return {nastepny_x, nastepny_y};
}

std::vector<int> StrategiaNajkrotszejDrogi::wyznaczSciezke(
    const Organizm& organizm,
    const Plansza& plansza) const {
    return shortestPath(
        plansza,
        organizm,
        zasieg_widzenia_);
}

SterownikOrganizmu::SterownikOrganizmu(std::unique_ptr<IStrategiaRuchu> strategia)
    : strategia_(std::move(strategia)) {
    assureconditions::assureSterownikStrategia(strategia_.get());
}

void SterownikOrganizmu::zmienStrategie(std::unique_ptr<IStrategiaRuchu> nowa_strategia) {
    assureconditions::assureSterownikStrategia(nowa_strategia.get());
    strategia_ = std::move(nowa_strategia);
}

bool SterownikOrganizmu::zrobRuch(
    Organizm& organizm,
    const Plansza& plansza) const {

    if (assureconditions::assureOrganizmMartwy(organizm.getStanEnergii())) {
        return false;
    }

    const auto aktualna_poz = organizm.getPozycja();
    std::vector<int> sciezka = organizm.getChosenPath();
    bool sciezka_aktualna = false;

    for (std::size_t i = 0; i + 3U < sciezka.size(); i += 2U) {
        if (sciezka[i] == aktualna_poz.first &&
            sciezka[i + 1] == aktualna_poz.second) {
            sciezka_aktualna = true;
            break;
        }
    }

    if (!sciezka_aktualna) {
        sciezka = strategia_->wyznaczSciezke(organizm, plansza);
        organizm.setChosenPath(sciezka, plansza);
    }

    std::pair<int, int> nastepna_poz = aktualna_poz;

    for (std::size_t i = 0; i + 3U < sciezka.size(); i += 2U) {
        if (sciezka[i] == aktualna_poz.first &&
            sciezka[i + 1] == aktualna_poz.second) {
            nastepna_poz = {sciezka[i + 2], sciezka[i + 3]};
            break;
        }
    }

    if (nastepna_poz == aktualna_poz) {
        nastepna_poz = strategia_->wyznaczNastepnyKrok(organizm, plansza);
    }

    if (nastepna_poz == aktualna_poz) {
        return false;
    }

    const auto& siatka = plansza.getPlansza();
    assureconditions::assureSterownikPozycjaNaPlanszy(nastepna_poz, plansza);
    const Pole& pole_docelowe = siatka[static_cast<std::size_t>(nastepna_poz.first)]
                                      [static_cast<std::size_t>(nastepna_poz.second)];

    const float koszt_ruchu = strategia_->obliczKosztPola(organizm, pole_docelowe);

    if (!assureconditions::assureOrganizmMaEnergie(organizm.getStanEnergii(), koszt_ruchu)) {
        return false;
    }

    organizm.setPozycja(nastepna_poz, plansza);
    organizm.updateStanEnergii(-koszt_ruchu);
    return true;
}