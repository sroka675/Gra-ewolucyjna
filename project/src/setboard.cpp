#include "../include/setboard.hpp"
#include "../include/assureconditions.hpp"

#include <cstddef>

SetBoard::SetBoard(const BoardVariables& board_variables)
    : board_variables_(board_variables),
      plansza_(
          board_variables.getWielkoscPlanszy().first,
          board_variables.getWielkoscPlanszy().second) {
    const int szerokosc = board_variables_.getWielkoscPlanszy().first;
    const int wysokosc = board_variables_.getWielkoscPlanszy().second;

    if (!board_variables_.getCele().empty()) {
        plansza_.setPoleType(
            {0, 0},
            board_variables_.getCele().front().getTiletype());
        plansza_.setCele(board_variables_.getCele());
    }

    if (!board_variables_.getPossibleSpawns().empty()) {
        if (wysokosc > 1 || szerokosc > 1) {
            plansza_.setPoleType(
                {wysokosc - 1, szerokosc - 1},
                board_variables_.getPossibleSpawns().front().getTiletype());
        }
        plansza_.setPossibleSpawns(board_variables_.getPossibleSpawns());
    }
}

void SetBoard::ustawPole(const std::pair<int, int>& pozycja, int typ_pola) {
    plansza_.setPoleType(pozycja, typ_pola);
}

std::unique_ptr<Symulacja> SetBoard::utworzSymulacje(int zasieg_widzenia) const {
    auto symulacja = std::make_unique<Symulacja>(
        plansza_,
        board_variables_,
        std::make_unique<StrategiaNajkrotszejDrogi>(zasieg_widzenia));

    const auto spawny = plansza_.findPossibleSpawns();
    const auto& start_cechy = board_variables_.getStartCechy();

    if (!start_cechy.empty()) {
        assureconditions::assureSymulacjaPolaStartowe(true, spawny);
        for (std::size_t i = 0; i < start_cechy.size(); ++i) {
            const auto& pozycja = spawny[i % spawny.size()];
            symulacja->dodajOrganizm(
                std::make_unique<Organizm>(pozycja, start_cechy[i]));
        }
    }

    return symulacja;
}
