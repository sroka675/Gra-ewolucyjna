#include "simulation.hpp"
#include "assureconditions.hpp"

#include <cmath>
#include <random>
#include <stdexcept>
#include <vector>

Symulacja::Symulacja(
    const Plansza& plansza,
    std::unique_ptr<IStrategiaRuchu> strategia)
    : Symulacja(plansza, BoardVariables(), std::move(strategia)) {}

Symulacja::Symulacja(
    const Plansza& plansza,
    const BoardVariables& board_variables,
    std::unique_ptr<IStrategiaRuchu> strategia)
    : plansza_(plansza),
      sterownik_(std::move(strategia)),
      endcechy_(board_variables.getEndCechy()) {
    if (!board_variables.getCele().empty()) {
        plansza_.setCele(board_variables.getCele());
    }
    if (!board_variables.getPossibleSpawns().empty()) {
        plansza_.setPossibleSpawns(board_variables.getPossibleSpawns());
    }

    // sterownik() validates the moved strategy
    assureconditions::assureSymulacjaCelNaPlanszy(plansza_.findCel(), plansza_);
}

void Symulacja::dodajOrganizm(std::unique_ptr<Organizm> organizm) {
    assureconditions::assureSymulacjaOrganizmNaPlanszy(organizm, plansza_);
    organizmy_.dodajOrganizm(std::move(organizm));
}

void Symulacja::wykonajTure() {
    constexpr float NAGRODA_ZA_CEL = 0.5f;
    constexpr float PROG_ROZMNAZANIA = 0.8f;
    constexpr float KOSZT_ROZMNAZANIA = 0.3f;

    // 1. Ruch wszystkich organizmów za pomocą SterownikOrganizmu
    const auto cel = plansza_.findCel();
    for (auto& org : organizmy_) {
        sterownik_.zrobRuch(*org, plansza_);

        // Jeśli organizm dotarł do celu, otrzymuje energię
        if (org->getPozycja() == cel &&
            !org->otrzymalNagrodeZaCelDzisiaj()) {
            org->updateStanEnergii(NAGRODA_ZA_CEL);
            org->oznaczNagrodeZaCelDzisiaj();
        }
    }

    // 2. Rozmnażanie (algorytm genetyczny) dla organizmów z wystarczającą energią
    std::vector<std::unique_ptr<Organizm>> nowe_organizmy;
    std::vector<Organizm*> gotowi_rodzice;

    for (auto& org : organizmy_) {
        if (assureconditions::assureOrganizmMaEnergie(org->getStanEnergii(), PROG_ROZMNAZANIA)) {
            gotowi_rodzice.push_back(org.get());
        }
    }

    for (std::size_t i = 0; i + 1 < gotowi_rodzice.size(); i += 2) {
        Organizm* rodzic1 = gotowi_rodzice[i];
        Organizm* rodzic2 = gotowi_rodzice[i + 1];

        Organizm potomek = reproduce(*rodzic1, *rodzic2);
        rodzic1->updateStanEnergii(-KOSZT_ROZMNAZANIA);
        rodzic2->updateStanEnergii(-KOSZT_ROZMNAZANIA);

        nowe_organizmy.push_back(std::make_unique<Organizm>(potomek));
    }

    for (auto& potomek : nowe_organizmy) {
        organizmy_.dodajOrganizm(std::move(potomek));
    }

    // 3. Usunięcie organizmów bez energii
    organizmy_.usunMartweOrganizmy();

    if (organizmy_.size() > maxLiczbaOrganizmow_) {
        maxLiczbaOrganizmow_ = organizmy_.size();
        nowyMaksimumWTrwajacymDniu_ = true;
    }

    ++licznikTur_;
    if (licznikTur_ % ILOSC_TUR_NA_DZIEN == 0U) {
        nowyDzien();
    }
}

void Symulacja::nowyDzien() {
    if (organizmy_.empty()) {
        return;
    }

    const std::vector<std::pair<int, int>> pola_startowe =
        plansza_.findPossibleSpawns();
    assureconditions::assureSymulacjaPolaStartowe(true, pola_startowe);

    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_int_distribution<std::size_t> wybierz_pole(
        0U,
        pola_startowe.size() - 1U);

    for (auto& organizm : organizmy_) {
        organizm->setPozycja(
            pola_startowe[wybierz_pole(generator)],
            plansza_);
        organizm->clearChosenPath();
        organizm->resetujNagrodeZaCelDzisiaj();
    }
}

bool Symulacja::czyCechyWszystkichOrganizmowBliskieCelowi() const {
    if (organizmy_.empty() || endcechy_.empty()) {
        return false;
    }

    for (const auto& organizm : organizmy_) {
        bool pasuje_do_celu = false;
        const auto& cechy_organizmu = organizm->getCechy().getWektorCech();

        for (const Cechy& cel : endcechy_) {
            const auto& cechy_celu = cel.getWektorCech();
            float suma_kwadratow_roznic = 0.0f;
            for (std::size_t i = 0; i < cechy_organizmu.size(); ++i) {
                const float roznica = cechy_organizmu[i] - cechy_celu[i];
                suma_kwadratow_roznic += roznica * roznica;
            }

            if (std::sqrt(suma_kwadratow_roznic) <= TOLERANCE_CECH) {
                pasuje_do_celu = true;
                break;
            }
        }

        if (!pasuje_do_celu) {
            return false;
        }
    }

    return true;
}

bool Symulacja::run() {
    maxLiczbaOrganizmow_ = organizmy_.size();
    dniBezNowegoMaksimum_ = 0;
    nowyMaksimumWTrwajacymDniu_ = false;

    for (int day = 0; day < MAX_DAYS; ++day) {
        for (int turn = 0; turn < ILOSC_TUR_NA_DZIEN; ++turn) {
            wykonajTure();
        }

        if (nowyMaksimumWTrwajacymDniu_) {
            dniBezNowegoMaksimum_ = 0;
        } else {
            ++dniBezNowegoMaksimum_;
        }
        nowyMaksimumWTrwajacymDniu_ = false;

        if (dniBezNowegoMaksimum_ >= ILOSC_DNI_BEZ_MAX_GDY_KONIEC) {
            return czyCechyWszystkichOrganizmowBliskieCelowi();
        }
    }

    return false;
}