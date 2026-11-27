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

Organizm Organizm::operator+(const Organizm& other) const {
    Cechy c = Cechy();
        for (int i = 0; i < ILOSC_CECH; ++i) {
            *c[i] = (this->cechy_[i] + other.cechy_[i]) / 2.0f;
            *c[i] += std::normal_distribution<float>(0.0f, VARIACJA_MUTACJI_GAUSS)(rng);
            *c[i] = std::max(0.0f, std::min(1.0f, *c[i])); // ograniczenie wartości cech do przedziału [0, 1]
    }
    return Organizm(other.pozycja_, c);
}