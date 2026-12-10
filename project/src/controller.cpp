#include "controller.hpp"
#include "pathing.hpp"

#include <cstddef>
#include <stdexcept>

StrategiaNajkrotszejDrogi::StrategiaNajkrotszejDrogi(int zasieg_widzenia)
    : zasieg_widzenia_(zasieg_widzenia) {
    if (zasieg_widzenia_ <= 0) {
        throw std::invalid_argument("Zasieg widzenia musi byc dodatni.");
    }
}

float StrategiaNajkrotszejDrogi::obliczKosztPola(const Organizm& organizm, const Pole& pole) const {
    const int typ_pola = pole.getTiletype();
    if (typ_pola < 0 || typ_pola >= ILOSC_TYPOW_POL) {
        throw std::out_of_range("Nieprawidlowy typ pola na planszy.");
    }

    const float adaptacja = organizm.getCechy()[0];
    const float koszt_bazowy = 0.05f * static_cast<float>(typ_pola + 1);
    const float mnoznik = 1.5f - adaptacja;
    return koszt_bazowy * mnoznik;
}

std::pair<int, int> StrategiaNajkrotszejDrogi::wyznaczNastepnyKrok(
    const Organizm& organizm,
    const Plansza& plansza,
    const std::pair<int, int>& cel) const {

    const auto& siatka = plansza.getPlansza();
    if (siatka.empty() || siatka[0].empty()) {
        throw std::invalid_argument("Plansza nie moze byc pusta.");
    }

    const std::size_t wysokosc = siatka.size();
    const std::size_t szerokosc = siatka[0].size();
    const auto [start_x, start_y] = organizm.getPozycja();

    if (start_x < 0 || start_x >= static_cast<int>(wysokosc) ||
        start_y < 0 || start_y >= static_cast<int>(szerokosc)) {
        throw std::out_of_range("Pozycja organizmu poza plansza.");
    }

    if (cel.first < 0 || cel.first >= static_cast<int>(wysokosc) ||
        cel.second < 0 || cel.second >= static_cast<int>(szerokosc)) {
        throw std::out_of_range("Cel ruchu znajduje sie poza plansza.");
    }

    if (start_x == cel.first && start_y == cel.second) {
        return {start_x, start_y};
    }

    std::vector<std::vector<float>> macierz_kosztow(wysokosc, std::vector<float>(szerokosc, 0.0f));
    for (std::size_t i = 0; i < wysokosc; ++i) {
        for (std::size_t j = 0; j < szerokosc; ++j) {
            macierz_kosztow[i][j] = obliczKosztPola(organizm, siatka[i][j]);
        }
    }

    const std::vector<int> sciezka = shortestPath(
        macierz_kosztow, start_x, start_y, zasieg_widzenia_, cel.first, cel.second);

    if (sciezka.size() < 4) {
        return {start_x, start_y};
    }

    // shortestPath odwraca wektor par (x, y), więc kolejny punkt ma kolejność [y1, x1]
    const int nastepny_y = sciezka[2];
    const int nastepny_x = sciezka[3];
    return {nastepny_x, nastepny_y};
}

SterownikOrganizmu::SterownikOrganizmu(std::unique_ptr<IStrategiaRuchu> strategia)
    : strategia_(std::move(strategia)) {
    if (!strategia_) {
        throw std::invalid_argument("Strategia ruchu nie moze byc pusta (nullptr).");
    }
}

void SterownikOrganizmu::zmienStrategie(std::unique_ptr<IStrategiaRuchu> nowa_strategia) {
    if (!nowa_strategia) {
        throw std::invalid_argument("Nowa strategia ruchu nie moze byc pusta (nullptr).");
    }
    strategia_ = std::move(nowa_strategia);
}

bool SterownikOrganizmu::zrobRuch(
    Organizm& organizm,
    const Plansza& plansza,
    const std::pair<int, int>& cel) const {

    if (organizm.getStanEnergii() <= 0.0f) {
        return false;
    }

    const auto aktualna_poz = organizm.getPozycja();
    const auto nastepna_poz = strategia_->wyznaczNastepnyKrok(organizm, plansza, cel);

    if (nastepna_poz == aktualna_poz) {
        return false;
    }

    const auto& siatka = plansza.getPlansza();
    const Pole& pole_docelowe = siatka[static_cast<std::size_t>(nastepna_poz.first)]
                                      [static_cast<std::size_t>(nastepna_poz.second)];

    const float koszt_ruchu = strategia_->obliczKosztPola(organizm, pole_docelowe);

    if (organizm.getStanEnergii() < koszt_ruchu) {
        return false;
    }

    organizm.setPozycja(nastepna_poz);
    organizm.updateStanEnergii(-koszt_ruchu);
    return true;
}