#include "../include/createlevels.hpp"
#include "../include/assureconditions.hpp"

#include <stdexcept>

CreateLevels::CreateLevels()
    : krok_(CreateLevelStep::ROZMIAR),
      poziom_() {}

void CreateLevels::ustawRozmiar(int szerokosc, int wysokosc) {
    assureconditions::assurePlanszaWymiary(szerokosc, wysokosc);
    poziom_.setWielkoscPlanszy({szerokosc, wysokosc});
    krok_ = CreateLevelStep::SPAWNY_I_CELE;
}

void CreateLevels::ustawSpawnyICele(
    const std::vector<Pole>& possiblespawns,
    const std::vector<Pole>& cele) {
    if (possiblespawns.empty() || cele.empty()) {
        throw std::invalid_argument(
            "Poziom musi zawierac co najmniej jeden typ spawnu i jeden typ celu.");
    }
    poziom_.setPossibleSpawns(possiblespawns);
    poziom_.setCele(cele);
    krok_ = CreateLevelStep::CECHY_STARTOWE;
}

void CreateLevels::ustawCechyStartowe(const std::vector<Cechy>& start_cechy) {
    if (start_cechy.empty()) {
        throw std::invalid_argument(
            "Poziom musi zawierac co najmniej jeden wektor cech startowych.");
    }
    poziom_.setStartCechy(start_cechy);
    krok_ = CreateLevelStep::CECHY_KONCOWE;
}

void CreateLevels::ustawCechyKoncowe(const std::vector<Cechy>& end_cechy) {
    if (end_cechy.empty()) {
        throw std::invalid_argument(
            "Poziom musi zawierac co najmniej jeden wektor cech koncowych.");
    }
    poziom_.setEndCechy(end_cechy);
    krok_ = CreateLevelStep::GOTOWY;
}

void CreateLevels::zapiszPoziom(const std::filesystem::path& nazwa_pliku) const {
    if (krok_ != CreateLevelStep::GOTOWY) {
        throw std::logic_error("Nie mozna zapisac niekompletnego poziomu.");
    }
    poziom_.zapiszDoPliku(nazwa_pliku);
}

void CreateLevels::reset() {
    krok_ = CreateLevelStep::ROZMIAR;
    poziom_ = BoardVariables();
}