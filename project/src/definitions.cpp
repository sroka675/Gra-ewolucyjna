#include "../include/definitions.hpp"
#include "../include/assureconditions.hpp"

#include<algorithm>
#include<vector>
#include<utility>
#include<random>
#include<ctime>
#include <cmath>

#define VARIACJA_MUTACJI_GAUSS 0.01f

float Cechy::operator[](const int& index) const {
    assureconditions::assureCechyIndeks(index, static_cast<int>(wektor_cech_.size()));
    return wektor_cech_[static_cast<std::size_t>(index)];
}

void Cechy::setCecha(int index, float value) {
    assureconditions::assureCechyIndeks(index, static_cast<int>(wektor_cech_.size()));
    wektor_cech_[static_cast<std::size_t>(index)] = value;
    RestrictRange();
}

Organizm::Organizm(
    const std::pair<int, int>& pozycja,
    const Cechy& cechy,
    const Plansza& plansza)
    : pozycja_(pozycja),
      cechy_(cechy),
      stan_energii_(0.5f),
      chosenpath_(),
      otrzymalNagrodeZaCelDzisiaj_(false) {
    assureconditions::assureOrganizmPozycjaNaPlanszy(pozycja_, plansza);
    cechy_.RestrictRange();
}

void Organizm::updateStanEnergii(float delta) {
    assureconditions::assureOrganizmEnergiaZmiana(stan_energii_, delta);
    stan_energii_ = std::max(stan_energii_ + delta, 0.0f);
}

void Organizm::setPozycja(
    const std::pair<int, int>& nowa_pozycja,
    const Plansza& plansza) {
    assureconditions::assureOrganizmPozycjaNaPlanszy(nowa_pozycja, plansza);
    pozycja_ = nowa_pozycja;
}

void Organizm::setChosenPath(
    const std::vector<int>& nowa_sciezka,
    const Plansza& plansza) {
    assureconditions::assureOrganizmSciezka(nowa_sciezka, pozycja_, plansza);
    chosenpath_ = nowa_sciezka;
}

Pole::Pole(int typ_pola)
    : typ(typ_pola) {
    assureconditions::assurePoleTyp(typ);
}

void Pole::setTiletype(int typ_pola) {
    assureconditions::assurePoleTyp(typ_pola);
    typ = typ_pola;
}

Plansza::Plansza(const int& szerokosc, const int& wysokosc) {
    assureconditions::assurePlanszaWymiary(szerokosc, wysokosc);
    plansza_ = std::vector<std::vector<Pole>>(wysokosc, std::vector<Pole>(szerokosc));
}

Plansza::Plansza(
    const int& szerokosc,
    const int& wysokosc,
    const std::vector<Pole>& cele)
{
    assureconditions::assurePlanszaWymiary(szerokosc, wysokosc);
    plansza_ = std::vector<std::vector<Pole>>(
        static_cast<std::size_t>(wysokosc),
        std::vector<Pole>(static_cast<std::size_t>(szerokosc)));
    setCele(cele);
}

void Plansza::setCele(const std::vector<Pole>& cele) {
    assureconditions::assurePlanszaCelNaPlanszy(plansza_, cele);
    cele_ = cele;
}

std::pair<int, int> Plansza::findCel() const {
    for (std::size_t x = 0; x < plansza_.size(); ++x) {
        for (std::size_t y = 0; y < plansza_[x].size(); ++y) {
            for (const Pole& cel : cele_) {
                if (plansza_[x][y].getTiletype() == cel.getTiletype()) {
                    return {static_cast<int>(x), static_cast<int>(y)};
                }
            }
        }
    }
    return {-1, -1};
}

void Plansza::setPossibleSpawns(const std::vector<Pole>& possiblespawns) {
    possiblespawns_ = possiblespawns;
}

bool Plansza::containsPosition(
    const std::pair<int, int>& position) const {
    return assureconditions::assurePlanszaPozycjaNaPlanszy(position, static_cast<int>(plansza_.size()), plansza_.empty() ? 0 : static_cast<int>(plansza_[0].size()));
}

void Plansza::setPoleType(
    const std::pair<int, int>& position,
    int typ_pola) {
    assureconditions::assurePlanszaPozycjaNaPlanszy(position, *this);
    assureconditions::assurePlanszaNieUsuwaOstatniegoCelu(plansza_, cele_, position, typ_pola);
    plansza_[static_cast<std::size_t>(position.first)]
            [static_cast<std::size_t>(position.second)]
                .setTiletype(typ_pola);
}

std::vector<std::pair<int, int>> Plansza::findPossibleSpawns() const {
    std::vector<std::pair<int, int>> positions;
    for (std::size_t x = 0; x < plansza_.size(); ++x) {
        for (std::size_t y = 0; y < plansza_[x].size(); ++y) {
            for (const Pole& spawn : possiblespawns_) {
                if (plansza_[x][y].getTiletype() == spawn.getTiletype()) {
                    positions.emplace_back(
                        static_cast<int>(x),
                        static_cast<int>(y));
                    break;
                }
            }
        }
    }
    return positions;
}


Cechy AverageCechy(const Cechy& first, const Cechy& second) {
    Cechy result;
    for (int i = 0; i < ILOSC_CECH; ++i) {
        result.setCecha(i, (first[i] + second[i]) / 2.0f);
    }
    return result;
}
void Cechy::RestrictRange() {
    for (int i = 0; i < ILOSC_CECH; ++i) {
        wektor_cech_[i] = std::max(0.0f, std::min(1.0f, wektor_cech_[i]));
    }
}
void Cechy::Mutate(const unsigned int& seed) {
    std::mt19937 local_rng(seed);
    for (int i = 0; i < ILOSC_CECH; ++i) {
        const float mutated_value =
            wektor_cech_[static_cast<std::size_t>(i)] +
            std::normal_distribution<float>(0.0f, VARIACJA_MUTACJI_GAUSS)(local_rng);
        wektor_cech_[static_cast<std::size_t>(i)] =
            std::max(0.0f, std::min(1.0f, mutated_value));
    }
}

Organizm reproduce(
    const Organizm& first,
    const Organizm& other,
    const Plansza& plansza,
    const unsigned int& seed) {
    Cechy c = AverageCechy(first.getCechy(), other.getCechy());
    c.Mutate(seed);
    c.RestrictRange();
    return Organizm(first.getPozycja(), c, plansza);
}

void ListaOrganizmow::dodajOrganizm(std::unique_ptr<Organizm> organizm) {
    assureconditions::assureListaOrganizmowNieNull(organizm.get());
    lista_organizmow_.push_back(std::move(organizm));
}

void ListaOrganizmow::usunMartweOrganizmy() {
    lista_organizmow_.erase(
        std::remove_if(
            lista_organizmow_.begin(),
            lista_organizmow_.end(),
            [](const std::unique_ptr<Organizm>& organizm) {
                return assureconditions::assureOrganizmMartwy(organizm->getStanEnergii());
            }),
        lista_organizmow_.end());
}