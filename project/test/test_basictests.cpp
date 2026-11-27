#include "gtest/gtest.h"

#include "../include/definitions.hpp"
#include <numeric>

TEST(CechyTesT, test_Cechy) {
    Cechy cechy;
    ASSERT_EQ(cechy.getWektorCech().size(), 4);
    ASSERT_EQ(cechy.getWektorCech()[0], 0.5f);
    ASSERT_EQ(cechy.getWektorCech()[1], 0.5f);
    ASSERT_EQ(cechy.getWektorCech()[2], 0.5f);
    ASSERT_EQ(cechy.getWektorCech()[3], 0.5f);
}

TEST(OrganizmTest, test_Organizm) {
    Cechy cechy;
    Organizm organizm({1, 2}, cechy);
    ASSERT_EQ(organizm.getPozycja().first, 1);
    ASSERT_EQ(organizm.getPozycja().second, 2);
    ASSERT_EQ(organizm.getCechy().getWektorCech().size(), 4);
}

TEST(PoleTest, test_Pole) {
    Pole pole;
    ASSERT_EQ(pole.getTiletype(), 0);
}
TEST(PlanszaTest, test_Plansza) {
    Plansza plansza(3, 2);
    ASSERT_EQ(plansza.getPlansza().size(), 2);
    ASSERT_EQ(plansza.getPlansza()[0].size(), 3);
    ASSERT_EQ(plansza.getPlansza()[1].size(), 3);
}

TEST(ListaOrganizmowTest, test_ListaOrganizmow) {
    ListaOrganizmow lista;
    Cechy cechy;
    Organizm organizm({1, 2}, cechy);
    lista.dodajOrganizm(std::make_unique<Organizm>(organizm));
    ASSERT_EQ(lista.getListaOrganizmow().size(), 1);
    ASSERT_EQ(lista.getListaOrganizmow()[0]->getPozycja().first, 1);
    ASSERT_EQ(lista.getListaOrganizmow()[0]->getPozycja().second, 2);
}

TEST(OrganizmTest, test_OrganizmOperatorPlus) {
    Cechy cechy1;
    Cechy cechy2;
    Organizm organizm1({3, 4}, cechy1);
    Organizm organizm2({3, 4}, cechy2);
    Organizm organizm3 = organizm1 + organizm2;
    ASSERT_EQ(organizm3.getPozycja().first, 3);
    ASSERT_EQ(organizm3.getPozycja().second, 4);
    ASSERT_EQ(organizm3.getCechy().getWektorCech().size(), 4);
    EXPECT_NE(std::accumulate(organizm3.getCechy().getWektorCech().begin(), organizm3.getCechy().getWektorCech().end(), 0.0f), 0.0f);
    EXPECT_NE(std::accumulate(organizm3.getCechy().getWektorCech().begin(), organizm3.getCechy().getWektorCech().end(), 0.0f), 4.0f);
    //sprawdza czy cechy są w przedziale [0, 1]
    for (const auto& cecha : organizm3.getCechy().getWektorCech()) {
        EXPECT_GE(cecha, 0.0f);
        EXPECT_LE(cecha, 1.0f);
    }
}
TEST(OrganizmTest, test_OrganizmUpdateStanEnergii) {
    Cechy cechy;
    Organizm organizm({5, 6}, cechy);
    organizm.updateStanEnergii(0.3f);
    ASSERT_EQ(organizm.getStanEnergii(), 0.8f);
    organizm.updateStanEnergii(-1.0f);
    ASSERT_EQ(organizm.getStanEnergii(), 0.0f); // stan energii nie może być ujemny
}