#include "gtest/gtest.h"
#include "createlevels.hpp"
#include "setboard.hpp"
#include "displaysimulation.hpp"
#include "displayresult.hpp"

TEST(CreateLevelsTest, PrzechodziPrzezWszystkieKrokiBudowyPoziomu) {
    CreateLevels creator;
    EXPECT_EQ(creator.getAktualnyKrok(), CreateLevelStep::ROZMIAR);

    creator.ustawRozmiar(6, 5);
    EXPECT_EQ(creator.getAktualnyKrok(), CreateLevelStep::SPAWNY_I_CELE);

    creator.ustawSpawnyICele({Pole(2)}, {Pole(1)});
    EXPECT_EQ(creator.getAktualnyKrok(), CreateLevelStep::CECHY_STARTOWE);

    Cechy start;
    creator.ustawCechyStartowe(start);
    EXPECT_EQ(creator.getAktualnyKrok(), CreateLevelStep::CECHY_KONCOWE);

    Cechy end;
    creator.ustawCechyKoncowe({end});
    EXPECT_EQ(creator.getAktualnyKrok(), CreateLevelStep::GOTOWY);
    EXPECT_EQ(creator.getPoziom().getWielkoscPlanszy(), std::make_pair(6, 5));
}

TEST(SetBoardTest, TworzyPlanszeISymulacjeZOrganizmamiStartowymi) {
    Cechy start;
    Cechy end;
    BoardVariables level({Pole(1)}, {Pole(2)}, start, {end}, {5, 5});

    SetBoard board_setup(level);
    auto sym = board_setup.utworzSymulacje(5);

    ASSERT_NE(sym, nullptr);
    ASSERT_EQ(sym->liczbaOrganizmow(), 1U);
    EXPECT_EQ(sym->getOrganizmy()[0]->getCechy()[0], start[0]);
}

TEST(DisplaySimulationTest, ObslugujeKamerePauzeIReset) {
    Cechy start;
    Cechy end;
    BoardVariables level({Pole(1)}, {Pole(2)}, start, {end}, {4, 4});
    SetBoard board_setup(level);

    DisplaySimulation display(board_setup.utworzSymulacje(4));
    display.przesunKamere(10.0f, -5.0f);
    display.zmienZoom(2.0f);

    EXPECT_FLOAT_EQ(display.getKamera().offset_x, 10.0f);
    EXPECT_FLOAT_EQ(display.getKamera().offset_y, -5.0f);
    EXPECT_FLOAT_EQ(display.getKamera().zoom, 2.0f);

    display.ustawPauze(true);
    EXPECT_FALSE(display.wykonajKrokJesliAktywna());

    display.ustawPauze(false);
    EXPECT_TRUE(display.wykonajKrokJesliAktywna());

    display.reset();
    EXPECT_FALSE(display.czyAktywna());
}

TEST(DisplayResultTest, LiczyStatystykiKoncoweIOdlegloscOdCelu) {
    Cechy start;
    Cechy end;
    BoardVariables level({Pole(1)}, {Pole(2)}, start, {end}, {3, 3});
    SetBoard board_setup(level);
    auto sym = board_setup.utworzSymulacje(3);

    DisplayResult result(*sym, level);
    EXPECT_TRUE(result.getStatystyki().sukces);
    EXPECT_EQ(result.getStatystyki().liczba_organizmow, 1U);
    EXPECT_FLOAT_EQ(result.getStatystyki().srednia_odleglosc_od_celu, 0.0f);
}