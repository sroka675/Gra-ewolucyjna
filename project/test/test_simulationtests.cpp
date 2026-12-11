#include <gtest/gtest.h>
#include "simulation.hpp"

TEST(SimulationTest, OrganizmPoruszaSieIZdobywaEnergieWCelu) {
    Plansza plansza(5, 5);
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5), {1, 1});

    Cechy cechy;
    sym.dodajOrganizm(std::make_unique<Organizm>(std::make_pair(0, 0), cechy));

    sym.wykonajTure(123);

    ASSERT_EQ(sym.liczbaOrganizmow(), 1U);
    EXPECT_EQ(sym.getOrganizmy()[0]->getPozycja(), std::make_pair(1, 1));
    EXPECT_GT(sym.getOrganizmy()[0]->getStanEnergii(), 0.5f);
}

TEST(SimulationTest, OrganizmyRozmnazajaSieGdyMajaDuzoEnergii) {
    Plansza plansza(5, 5);
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5), {1, 1});

    Cechy cechy;
    auto org1 = std::make_unique<Organizm>(std::make_pair(0, 0), cechy);
    auto org2 = std::make_unique<Organizm>(std::make_pair(0, 1), cechy);
    org1->updateStanEnergii(0.5f); // energia = 1.0
    org2->updateStanEnergii(0.5f); // energia = 1.0

    sym.dodajOrganizm(std::move(org1));
    sym.dodajOrganizm(std::move(org2));

    sym.wykonajTure(99);

    EXPECT_EQ(sym.liczbaOrganizmow(), 3U);
}

TEST(SimulationTest, MartweOrganizmySaUsuwane) {
    Plansza plansza(5, 5);
    Symulacja sym(plansza, std::make_unique<StrategiaNajkrotszejDrogi>(5), {4, 4});

    Cechy cechy;
    auto martwy = std::make_unique<Organizm>(std::make_pair(0, 0), cechy);
    martwy->updateStanEnergii(-10.0f); // energia = 0.0

    sym.dodajOrganizm(std::move(martwy));
    sym.wykonajTure(42);

    EXPECT_EQ(sym.liczbaOrganizmow(), 0U);
}