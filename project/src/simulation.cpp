#include "simulation.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

Symulacja::Symulacja(
    const Plansza& plansza,
    std::unique_ptr<IStrategiaRuchu> strategia,
    const std::pair<int, int>& cel)
    : plansza_(plansza),
      sterownik_(std::move(strategia)),
      cel_(cel) {}

void Symulacja::dodajOrganizm(std::unique_ptr<Organizm> organizm) {
    if (!organizm) {
        throw std::invalid_argument("Organizm nie moze byc pusty (nullptr).");
    }
    organizmy_.dodajOrganizm(std::move(organizm));
}

void Symulacja::wykonajTure(unsigned int seed) {
    constexpr float NAGRODA_ZA_CEL = 0.5f;
    constexpr float PROG_ROZMNAZANIA = 0.8f;
    constexpr float KOSZT_ROZMNAZANIA = 0.3f;

    // 1. Ruch wszystkich organizmów za pomocą SterownikOrganizmu
    for (auto& org : organizmy_) {
        sterownik_.zrobRuch(*org, plansza_, cel_);

        // Jeśli organizm dotarł do celu, otrzymuje energię
        if (org->getPozycja() == cel_) {
            org->updateStanEnergii(NAGRODA_ZA_CEL);
        }
    }

    // 2. Rozmnażanie (algorytm genetyczny) dla organizmów z wystarczającą energią
    std::vector<std::unique_ptr<Organizm>> nowe_organizmy;
    std::vector<Organizm*> gotowi_rodzice;

    for (auto& org : organizmy_) {
        if (org->getStanEnergii() >= PROG_ROZMNAZANIA) {
            gotowi_rodzice.push_back(org.get());
        }
    }

    for (std::size_t i = 0; i + 1 < gotowi_rodzice.size(); i += 2) {
        Organizm* rodzic1 = gotowi_rodzice[i];
        Organizm* rodzic2 = gotowi_rodzice[i + 1];

        Organizm potomek = reproduce(*rodzic1, *rodzic2, seed + static_cast<unsigned int>(i));
        rodzic1->updateStanEnergii(-KOSZT_ROZMNAZANIA);
        rodzic2->updateStanEnergii(-KOSZT_ROZMNAZANIA);

        nowe_organizmy.push_back(std::make_unique<Organizm>(potomek));
    }

    for (auto& potomek : nowe_organizmy) {
        organizmy_.dodajOrganizm(std::move(potomek));
    }

    // 3. Usunięcie organizmów bez energii
    organizmy_.erase(
        std::remove_if(
            organizmy_.begin(),
            organizmy_.end(),
            [](const std::unique_ptr<Organizm>& org) {
                return org->getStanEnergii() <= 0.0f;
            }),
        organizmy_.end());
}