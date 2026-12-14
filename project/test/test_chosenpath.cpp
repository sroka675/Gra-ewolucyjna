#include "gtest/gtest.h"

#include "boardvariables.hpp"
#include "controller.hpp"

TEST(OrganizmChosenPathTest, StartsWithEmptyChosenPath) {
    Cechy cechy;
    Organizm organizm({0, 0}, cechy);

    EXPECT_TRUE(organizm.getChosenPath().empty());
}

TEST(OrganizmChosenPathTest, StoresAndClearsChosenPath) {
    Cechy cechy;
    Organizm organizm({0, 0}, cechy);
    Plansza plansza(3, 3);

    organizm.setChosenPath({0, 0, 1, 1, 2, 2}, plansza);

    ASSERT_EQ(organizm.getChosenPath().size(), 6U);
    EXPECT_EQ(organizm.getChosenPath()[4], 2);
    EXPECT_EQ(organizm.getChosenPath()[5], 2);

    organizm.clearChosenPath();
    EXPECT_TRUE(organizm.getChosenPath().empty());
}

TEST(ControllerChosenPathTest, MovementStoresFullPathInOrganism) {
    Plansza plansza(5, 5);
    plansza.setPoleType({2, 2}, 1);
    plansza.setCele({Pole(1)});
    Cechy cechy;
    Organizm organizm({0, 0}, cechy);
    SterownikOrganizmu sterownik(std::make_unique<StrategiaNajkrotszejDrogi>(5));

    EXPECT_TRUE(sterownik.zrobRuch(organizm, plansza));
    EXPECT_EQ(organizm.getPozycja(), std::make_pair(1, 1));

    ASSERT_GE(organizm.getChosenPath().size(), 6U);
    EXPECT_EQ(organizm.getChosenPath()[0], 0);
    EXPECT_EQ(organizm.getChosenPath()[1], 0);
    EXPECT_EQ(organizm.getChosenPath()[4], 2);
    EXPECT_EQ(organizm.getChosenPath()[5], 2);
}
