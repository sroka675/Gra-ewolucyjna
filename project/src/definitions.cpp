#include "../include/definitions.hpp"

#include<algorithm>
#include<vector>
#include<utility>
#include<random>
#include<ctime>

std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
#define VARIACJA_MUTACJI_GAUSS 0.01f

Plansza::Plansza(const int& szerokosc, const int& wysokosc) {
    plansza_.resize(wysokosc);
    for (int i = 0; i < wysokosc; ++i) {
        plansza_[i].resize(szerokosc);
        for (int j = 0; j < szerokosc; ++j) {
            plansza_[i][j] = Pole();
        }
    }
}

Cechy AverageCechy(const Cechy& first, const Cechy& second) {
    Cechy result;
    for (int i = 0; i < ILOSC_CECH; ++i) {
        *result[i] = (first[i] + second[i]) / 2.0f;
    }
    return result;
}
void Cechy::RestrictRange() {
    for (int i = 0; i < ILOSC_CECH; ++i) {
        wektor_cech_[i] = std::max(0.0f, std::min(1.0f, wektor_cech_[i]));
    }
}
void Cechy::Mutate(const unsigned int& seed) {
    std::mt19937 local_rng(seed);
        for (int i = 0; i < ILOSC_CECH; ++i) {
            wektor_cech_[i] += std::normal_distribution<float>(0.0f, VARIACJA_MUTACJI_GAUSS)(local_rng);
        }
}

Organizm reproduce(const Organizm& first, const Organizm& other, const unsigned int& seed) {
    Cechy c = AverageCechy(first.getCechy(), other.getCechy());
    c.Mutate(seed);
    c.RestrictRange();
    return Organizm(first.getPozycja(), c);
}