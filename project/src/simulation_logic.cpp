#include "definitions.hpp"
#include "pathing.hpp"

#include <cmath>
#include <limits>
#include <random>

float obliczKosztRuchu(const Organizm& organizm, const Pole& pole) {
    const int typ_pola = pole.getTiletype();
    const float adaptacja = organizm.getCechy()[0];
    const float koszt_bazowy = 0.05f * static_cast<float>(typ_pola + 1);
    const float mnoznik = 1.5f - adaptacja;
    return koszt_bazowy * mnoznik;
}

void Organizm::wyznaczDroge(const Plansza& plansza, int zasieg) {
    sciezka_.clear();

    const int wys = plansza.getWysokosc();
    const int szer = plansza.getSzerokosc();
    if (wys == 0 || szer == 0) return;

    int najlepszy_x = -1;
    int najlepszy_y = -1;
    int min_dystans = std::numeric_limits<int>::max();

    for (int i = 0; i < wys; ++i) {
        for (int j = 0; j < szer; ++j) {
            if (plansza.getPole(i, j).isGoal()) {
                const int dyst = std::abs(i - pozycja_.first) + std::abs(j - pozycja_.second);
                if (dyst < min_dystans) {
                    min_dystans = dyst;
                    najlepszy_x = i;
                    najlepszy_y = j;
                }
            }
        }
    }

    if (najlepszy_x == -1) return;

    sciezka_ = shortestPath(plansza, *this, zasieg, najlepszy_x, najlepszy_y);
    if (!sciezka_.empty() && sciezka_.front() == pozycja_) {
        sciezka_.erase(sciezka_.begin());
    }
}

bool Organizm::zrobKrok(const Plansza& plansza) {
    if (stan_energii_ <= 0.0f) return false;

    if (sciezka_.empty()) {
        wyznaczDroge(plansza);
    }
    if (sciezka_.empty()) return false;

    const std::pair<int, int> nastepny = sciezka_.front();
    const float koszt = obliczKosztRuchu(*this, plansza.getPole(nastepny.first, nastepny.second));

    if (stan_energii_ < koszt) return false;

    pozycja_ = nastepny;
    sciezka_.erase(sciezka_.begin());
    updateStanEnergii(-koszt);

    if (plansza.getPole(pozycja_.first, pozycja_.second).isGoal()) {
        updateStanEnergii(0.5f);
    }
    return true;
}

void ListaOrganizmow::krok_symulacji(
    const Plansza& plansza,
    int co_ile_rozmnazanie,
    int max_wiek,
    unsigned int seed)
{
    ++licznik_krokow_;

    for (auto& org : *this) {
        org->zrobKrok(plansza);
        org->zwiekszWiek();
    }

    if (co_ile_rozmnazanie > 0 && licznik_krokow_ % co_ile_rozmnazanie == 0) {
        rozmnozWszystkie(seed + static_cast<unsigned int>(licznik_krokow_));
    }

    usunPrzestarzale(max_wiek);
}

void ListaOrganizmow::rozmnozWszystkie(unsigned int seed) {
    std::vector<std::unique_ptr<Organizm>> nowe;
    const std::size_t n = this->size();

    for (std::size_t i = 0; i + 1 < n; i += 2) {
        Organizm potomek = reproduce(
            *((*this)[i]),
            *((*this)[i + 1]),
            seed + static_cast<unsigned int>(i));
        nowe.push_back(std::make_unique<Organizm>(potomek));
    }

    for (auto& p : nowe) {
        dodajOrganizm(std::move(p));
    }
}

void ListaOrganizmow::usunPrzestarzale(int max_wiek) {
    this->erase(
        std::remove_if(
            this->begin(),
            this->end(),
            [max_wiek](const std::unique_ptr<Organizm>& org) {
                return org->getWiek() >= max_wiek || org->getStanEnergii() <= 0.0f;
            }),
        this->end());
}

std::vector<std::pair<int, int>> losujMiejscaNaPlanszy(
    const Plansza& plansza,
    int ile,
    unsigned int seed)
{
    const int wys = plansza.getWysokosc();
    const int szer = plansza.getSzerokosc();
    if (wys <= 0 || szer <= 0 || ile <= 0) return {};

    std::vector<std::pair<int, int>> wszystkie;
    wszystkie.reserve(static_cast<std::size_t>(wys * szer));
    for (int i = 0; i < wys; ++i) {
        for (int j = 0; j < szer; ++j) {
            wszystkie.emplace_back(i, j);
        }
    }

    std::mt19937 rng(seed);
    std::shuffle(wszystkie.begin(), wszystkie.end(), rng);

    const std::size_t limit = std::min(static_cast<std::size_t>(ile), wszystkie.size());
    wszystkie.resize(limit);
    return wszystkie;
}

void PopulateOrganizm(ListaOrganizmow& lista, const Plansza& plansza, int ile, unsigned int seed) {
    const auto miejsca = losujMiejscaNaPlanszy(plansza, ile, seed);
    for (const auto& pos : miejsca) {
        Cechy cechy;
        lista.dodajOrganizm(std::make_unique<Organizm>(pos, cechy));
    }
}

void PopulateGoals(Plansza& plansza, int ile, unsigned int seed) {
    const auto miejsca = losujMiejscaNaPlanszy(plansza, ile, seed);
    for (const auto& pos : miejsca) {
        plansza.getPole(pos.first, pos.second).setGoal(true);
    }
}