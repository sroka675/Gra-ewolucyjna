#include <gtest/gtest.h>
#include "simulation.hpp"

TEST(SimulationTest, OrganizmPoruszaSieIZdobywaEnergieWCelu) {
    Plansza plansza(5, 5);
    plansza.setPoleType({1, 1}, 1);
    plansza.setCele({Pole(1)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5));

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    sym.wykonajTure();

    ASSERT_EQ(sym.liczbaOrganizmow(), 1U);
    EXPECT_EQ(sym.getOrganizmy()[0]->getPozycja(), std::make_pair(1, 1));
    EXPECT_GT(sym.getOrganizmy()[0]->getStanEnergii(), 0.5f);
}

TEST(SimulationTest, OrganizmyRozmnazajaSieGdyMajaDuzoEnergii) {
    Plansza plansza(5, 5);
    plansza.setPoleType({1, 1}, 1);
    plansza.setCele({Pole(1)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5));

    Cechy cechy;
    auto org1 = std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza);
    auto org2 = std::make_unique<Organizm>(
        std::make_pair(0, 1), cechy, plansza);
    org1->updateStanEnergii(0.5f); // energia = 1.0
    org2->updateStanEnergii(0.5f); // energia = 1.0

    sym.dodajOrganizm(std::move(org1));
    sym.dodajOrganizm(std::move(org2));

    sym.wykonajTure();

    EXPECT_EQ(sym.liczbaOrganizmow(), 3U);
}

TEST(SimulationTest, MartweOrganizmySaUsuwane) {
    Plansza plansza(5, 5);
    plansza.setPoleType({4, 4}, 1);
    plansza.setCele({Pole(1)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5));

    Cechy cechy;
    auto martwy = std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza);
    martwy->updateStanEnergii(-10.0f); // energia = 0.0

    sym.dodajOrganizm(std::move(martwy));
    sym.wykonajTure();

    EXPECT_EQ(sym.liczbaOrganizmow(), 0U);
}

TEST(SimulationTest, NowyDzienLosowoRozmieszczaOrganizmyNaPolachStartowych) {
    Plansza plansza(5, 5);
    plansza.setPoleType({0, 0}, 1);
    plansza.setPoleType({2, 2}, 2);
    plansza.setPoleType({4, 4}, 3);
    plansza.setCele({Pole(1)});
    plansza.setPossibleSpawns({Pole(2), Pole(3)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5));

    Cechy cechy;
    auto pierwszy = std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza);
    pierwszy->setChosenPath({0, 0, 1, 1}, plansza);
    sym.dodajOrganizm(std::move(pierwszy));
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    sym.nowyDzien();

    const std::pair<int, int> spawn_a{2, 2};
    const std::pair<int, int> spawn_b{4, 4};
    for (const auto& organizm : sym.getOrganizmy()) {
        EXPECT_TRUE(
            organizm->getPozycja() == spawn_a ||
            organizm->getPozycja() == spawn_b);
    }
    EXPECT_TRUE(sym.getOrganizmy()[0]->getChosenPath().empty());
}

TEST(SimulationTest, NowyDzienAutomatycznieAktywujeSiePoDziesieciuTurach) {
    Plansza plansza(5, 5);
    plansza.setPoleType({0, 0}, 1);
    plansza.setPoleType({4, 4}, 2);
    plansza.setCele({Pole(1)});
    plansza.setPossibleSpawns({Pole(2)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5));

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    for (int i = 0; i < ILOSC_TUR_NA_DZIEN - 1; ++i) {
        sym.wykonajTure();
    }
    EXPECT_EQ(sym.getOrganizmy()[0]->getPozycja(), std::make_pair(0, 0));

    sym.wykonajTure();
    EXPECT_EQ(sym.getOrganizmy()[0]->getPozycja(), std::make_pair(4, 4));
}

TEST(SimulationTest, NagrodaZaCelJestPrzyznawanaRazNaDzien) {
    Plansza plansza(3, 3);
    plansza.setPoleType({0, 0}, 1);
    plansza.setCele({Pole(1)});
    plansza.setPossibleSpawns({Pole(1)});
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(3));

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    sym.wykonajTure();
    EXPECT_FLOAT_EQ(sym.getOrganizmy()[0]->getStanEnergii(), 1.0f);

    for (int i = 1; i < ILOSC_TUR_NA_DZIEN; ++i) {
        sym.wykonajTure();
    }
    EXPECT_FLOAT_EQ(sym.getOrganizmy()[0]->getStanEnergii(), 1.0f);

    sym.wykonajTure();
    EXPECT_FLOAT_EQ(sym.getOrganizmy()[0]->getStanEnergii(), 1.5f);
}

TEST(SimulationTest, RunZwracaTrueGdyPoStagnacjiCechyOsiagajaCel) {
    Plansza plansza(3, 3);
    plansza.setPoleType({0, 0}, 1);
    plansza.setCele({Pole(1)});
    Cechy cel;
    BoardVariables variables(
        {Pole(1)},
        {Pole(1)},
        {},
        {cel},
        {3, 3});
    Symulacja sym(
        plansza,
        variables,
        std::make_unique<StrategiaNajkrotszejDrogi>(3));

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    EXPECT_TRUE(sym.run());
}

TEST(SimulationTest, RunZwracaFalseGdyCechyNieOsiagajaCeluPoStagnacji) {
    Plansza plansza(3, 3);
    plansza.setPoleType({0, 0}, 1);
    plansza.setCele({Pole(1)});
    Cechy cel;
    cel.setCecha(0, 1.0f);
    BoardVariables variables(
        {Pole(1)},
        {Pole(1)},
        {},
        {cel},
        {3, 3});
    Symulacja sym(
        plansza,
        variables,
        std::make_unique<StrategiaNajkrotszejDrogi>(3));

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(
        std::make_pair(0, 0), cechy, plansza));

    EXPECT_FALSE(sym.run());
}

TEST(SimulationTest, CechyWszystkichOrganizmowMuszaPasowacDoCelow) {
    Plansza plansza(3, 3);
    plansza.setPoleType({0, 0}, 1);
    plansza.setCele({Pole(1)});
    Cechy cel;
    BoardVariables variables(
        {Pole(1)},
        {Pole(1)},
        {},
        {cel},
        {3, 3});
    Symulacja sym(
        plansza,
        variables,
        std::make_unique<StrategiaNajkrotszejDrogi>(3));

    Cechy dopasowane;
    Cechy niedopasowane;
    niedopasowane.setCecha(0, 1.0f);
    sym.dodajOrganizm(
        std::make_unique<Organizm>(
            std::make_pair(0, 0), dopasowane, plansza));
    sym.dodajOrganizm(
        std::make_unique<Organizm>(
            std::make_pair(0, 0), niedopasowane, plansza));

    EXPECT_FALSE(sym.czyCechyWszystkichOrganizmowBliskieCelowi());
}