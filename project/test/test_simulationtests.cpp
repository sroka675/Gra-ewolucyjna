#include <gtest/gtest.h>
#include "definitions.hpp"

TEST(SimulationLogicTest, PopulateGoalsIOganizmTworzyPoprawnaLiczbe) {
    Plansza plansza(5, 5);
    PopulateGoals(plansza, 3, 10);

    int cele = 0;
    for (int i = 0; i < plansza.getWysokosc(); ++i) {
        for (int j = 0; j < plansza.getSzerokosc(); ++j) {
            if (plansza.getPole(i, j).isGoal()) ++cele;
        }
    }
    EXPECT_EQ(cele, 3);

    ListaOrganizmow lista;
    PopulateOrganizm(lista, plansza, 4, 20);
    EXPECT_EQ(lista.size(), 4U);
}

TEST(SimulationLogicTest, KrokSymulacjiLiczyKrokiRozmnazaIUsuwaStare) {
    Plansza plansza(5, 5);
    plansza.getPole(4, 4).setGoal(true);

    ListaOrganizmow lista;
    Cechy cechy;
    lista.dodajOrganizm(std::make_unique<Organizm>(std::make_pair(0, 0), cechy));
    lista.dodajOrganizm(std::make_unique<Organizm>(std::make_pair(0, 1), cechy));

    lista.krok_symulacji(plansza, 2, 3, 42);
    EXPECT_EQ(lista.getLicznikKrokow(), 1);
    EXPECT_EQ(lista.size(), 2U);

    lista.krok_symulacji(plansza, 2, 3, 42);
    EXPECT_EQ(lista.getLicznikKrokow(), 2);
    EXPECT_EQ(lista.size(), 3U);

    lista.krok_symulacji(plansza, 2, 3, 42);
    EXPECT_EQ(lista.getLicznikKrokow(), 3);
    EXPECT_EQ(lista.size(), 1U);
}