#include "gtest/gtest.h"

#include "../include/definitions.hpp"
#include <numeric>
#include <limits>

#define TEST_SEED 2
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
    Organizm organizm3 = reproduce(organizm1, organizm2, TEST_SEED);
    ASSERT_EQ(organizm3.getPozycja().first, 3);
    ASSERT_EQ(organizm3.getPozycja().second, 4);
    ASSERT_EQ(organizm3.getCechy().getWektorCech().size(), 4);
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

TEST(StateInvariantTest, CechaSetterRejectsValuesOutsideValidRange) {
    Cechy cechy;

    EXPECT_THROW(cechy.setCecha(0, 1.1f), std::invalid_argument);
    EXPECT_THROW(cechy.setCecha(ILOSC_CECH, 0.5f), std::out_of_range);
    EXPECT_FLOAT_EQ(cechy[0], 0.5f);
}

TEST(StateInvariantTest, MovingTraitsDoesNotInvalidateSourceObject) {
    Cechy source;
    Cechy moved(std::move(source));

    ASSERT_EQ(source.getWektorCech().size(), static_cast<std::size_t>(ILOSC_CECH));
    ASSERT_EQ(moved.getWektorCech().size(), static_cast<std::size_t>(ILOSC_CECH));
    EXPECT_FLOAT_EQ(source[0], 0.5f);
}

TEST(StateInvariantTest, PoleSetterRejectsInvalidTileTypeWithoutChangingState) {
    Pole pole(1);

    EXPECT_THROW(pole.setTiletype(ILOSC_TYPOW_POL), std::out_of_range);
    EXPECT_EQ(pole.getTiletype(), 1);
}

TEST(StateInvariantTest, PlanszaRejectsGoalsNotPresentOnBoard) {
    Plansza plansza(3, 3);

    EXPECT_THROW(plansza.setCele({Pole(1)}), std::invalid_argument);
    EXPECT_TRUE(plansza.getCele().empty());
}

TEST(StateInvariantTest, PlanszaCannotRemoveItsLastGoalTile) {
    Plansza plansza(3, 3);
    plansza.setPoleType({1, 1}, 1);
    plansza.setCele({Pole(1)});

    EXPECT_THROW(
        plansza.setPoleType({1, 1}, 0),
        std::invalid_argument);
    EXPECT_EQ(
        plansza.getPlansza()[1][1].getTiletype(),
        1);
}

TEST(StateInvariantTest, OrganismPositionSetterRejectsOutOfBoardPosition) {
    Plansza plansza(3, 3);
    Cechy cechy;
    Organizm organizm({0, 0}, cechy);

    EXPECT_THROW(
        organizm.setPozycja({3, 0}, plansza),
        std::out_of_range);
    EXPECT_EQ(organizm.getPozycja(), std::make_pair(0, 0));
}

TEST(StateInvariantTest, OrganismRejectsNonFiniteEnergyUpdate) {
    Cechy cechy;
    Organizm organizm({0, 0}, cechy);

    EXPECT_THROW(
        organizm.updateStanEnergii(std::numeric_limits<float>::infinity()),
        std::invalid_argument);
    EXPECT_FLOAT_EQ(organizm.getStanEnergii(), 0.5f);
}