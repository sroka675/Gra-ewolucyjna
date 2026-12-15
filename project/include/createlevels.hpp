#ifndef INCLUDE_CREATELEVELS_HPP_
#define INCLUDE_CREATELEVELS_HPP_

#include "boardvariables.hpp"

#include <filesystem>
#include <vector>

enum class CreateLevelStep {
    ROZMIAR,
    SPAWNY_I_CELE,
    CECHY_STARTOWE,
    CECHY_KONCOWE,
    GOTOWY
};

class CreateLevels {
public:
    CreateLevels();

    CreateLevelStep getAktualnyKrok() const { return krok_; }
    const BoardVariables& getPoziom() const { return poziom_; }

    void ustawRozmiar(int szerokosc, int wysokosc);
    void ustawSpawnyICele(
        const std::vector<Pole>& possiblespawns,
        const std::vector<Pole>& cele);
    void ustawCechyStartowe(const std::vector<Cechy>& start_cechy);
    void ustawCechyKoncowe(const std::vector<Cechy>& end_cechy);

    void zapiszPoziom(const std::filesystem::path& nazwa_pliku) const;
    void reset();

private:
    CreateLevelStep krok_;
    BoardVariables poziom_;
};

#endif /* INCLUDE_CREATELEVELS_HPP_ */
