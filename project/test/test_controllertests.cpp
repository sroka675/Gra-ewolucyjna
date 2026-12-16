#include <gtest/gtest.h>
#include "controller.hpp"

TEST(ControllerTest, OrganizmWykonujePoprawnyKrokWStroneCelu) {
    Plansza plansza(5, 5);
    plansza.setPoleType({2, 2}, 1);
    plansza.setCele({Pole(1)});
    Cechy cechy;
    Organizm org({0, 0}, cechy, plansza);
    SterownikOrganizmu sterownik(std::make_unique<StrategiaNajkrotszejDrogi>(5));

    const float energia_przed = org.getStanEnergii();
    const bool ruszyl_sie = sterownik.zrobRuch(org, plansza);

    EXPECT_TRUE(ruszyl_sie);
    EXPECT_EQ(org.getPozycja(), std::make_pair(1, 1));
    EXPECT_LT(org.getStanEnergii(), energia_przed);
}

TEST(ControllerTest, BrakRuchuGdyBrakEnergii) {
    Plansza plansza(5, 5);
    plansza.setPoleType({2, 2}, 1);
    plansza.setCele({Pole(1)});
    Cechy cechy;
    Organizm org({0, 0}, cechy, plansza);
    org.updateStanEnergii(-10.0f);

    SterownikOrganizmu sterownik(std::make_unique<StrategiaNajkrotszejDrogi>(5));

    EXPECT_FALSE(sterownik.zrobRuch(org, plansza));
    EXPECT_EQ(org.getPozycja(), std::make_pair(0, 0));
}

TEST(ControllerTest, RzucaWyjatekDlaBlednychDanych) {
    EXPECT_THROW(StrategiaNajkrotszejDrogi(0), std::invalid_argument);
    EXPECT_THROW(SterownikOrganizmu(nullptr), std::invalid_argument);

    Plansza plansza(3, 3);
    Cechy cechy;
    Organizm org({0, 0}, cechy, plansza);
    SterownikOrganizmu sterownik(std::make_unique<StrategiaNajkrotszejDrogi>(5));

    EXPECT_FALSE(sterownik.zrobRuch(org, plansza));
}