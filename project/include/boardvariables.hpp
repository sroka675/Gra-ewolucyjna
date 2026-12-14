#ifndef INCLUDE_BOARDVARIABLES_HPP_
#define INCLUDE_BOARDVARIABLES_HPP_

#include "definitions.hpp"

#include <filesystem>
#include <utility>
#include <vector>

// obiekt klasy będzie naszym "poziomem" (dlatego consty)

class BoardVariables {
public:
    BoardVariables();
    BoardVariables(
        const std::vector<Pole>& cele,
        const std::vector<Pole>& possiblespawns,
        const std::vector<Cechy>& startcechy,
        const std::vector<Cechy>& endcechy,
        const std::pair<int, int>& wielkosc_planszy);

    const std::vector<Pole>& getCele() const { return cele_; }
    const std::vector<Pole>& getPossibleSpawns() const { return possiblespawns_; }
    const std::vector<Cechy>& getStartCechy() const { return startcechy_; }
    const std::vector<Cechy>& getEndCechy() const { return endcechy_; }
    const std::pair<int, int>& getWielkoscPlanszy() const {
        return wielkosc_planszy_;
    }

    void setCele(const std::vector<Pole>& cele);
    void setPossibleSpawns(const std::vector<Pole>& possiblespawns);
    void setStartCechy(const std::vector<Cechy>& startcechy);
    void setEndCechy(const std::vector<Cechy>& endcechy);
    void setWielkoscPlanszy(const std::pair<int, int>& wielkosc_planszy);

    void zapiszDoPliku(const std::filesystem::path& nazwa_pliku) const;
    static BoardVariables wczytajZPliku(
        const std::filesystem::path& nazwa_pliku);
    static void usunPlik(const std::filesystem::path& nazwa_pliku);

private:
    std::vector<Pole> cele_;
    std::vector<Pole> possiblespawns_;
    std::vector<Cechy> startcechy_;
    std::vector<Cechy> endcechy_;
    std::pair<int, int> wielkosc_planszy_;
};

#endif /* INCLUDE_BOARDVARIABLES_HPP_ */
