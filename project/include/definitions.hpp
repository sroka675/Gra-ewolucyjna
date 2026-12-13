#ifndef INCLUDE_DEFINITIONS_HPP_
#define INCLUDE_DEFINITIONS_HPP_

#include <algorithm>
#include <cstddef>
#include <ctime>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#define ILOSC_CECH 4
#define ILOSC_TYPOW_POL 4

enum class StanGry {
    MENU,
    TWORZENIE_PLANSZY,
    SYMULACJA,
    REZULTAT
};

class Plansza;

class Cechy {
public:
    Cechy() : wektor_cech_(ILOSC_CECH, 0.5f) {}
    const std::vector<float>& getWektorCech() const { return wektor_cech_; }
    float* operator[](const int& index) { return &wektor_cech_[static_cast<std::size_t>(index)]; }
    float operator[](const int& index) const { return wektor_cech_[static_cast<std::size_t>(index)]; }
    void RestrictRange();
    void Mutate(const unsigned int& seed);

private:
    std::vector<float> wektor_cech_;
};
Cechy AverageCechy(const Cechy& first, const Cechy& second);

class Pole {
public:
    Pole() : typ(0), jest_celem_(false) {}
    const int& getTiletype() const { return typ; }
    bool isGoal() const { return jest_celem_; }
    void setGoal(bool cel) { jest_celem_ = cel; }

private:
    int typ;
    bool jest_celem_;
};

class Plansza : public Pole {
public:
    Plansza(const int& szerokosc, const int& wysokosc)
        : plansza_(static_cast<std::size_t>(wysokosc), std::vector<Pole>(static_cast<std::size_t>(szerokosc))) {}
    const std::vector<std::vector<Pole>>& getPlansza() const { return plansza_; }
    int getWysokosc() const { return static_cast<int>(plansza_.size()); }
    int getSzerokosc() const { return plansza_.empty() ? 0 : static_cast<int>(plansza_[0].size()); }
    Pole& getPole(int x, int y) {
        return plansza_.at(static_cast<std::size_t>(x)).at(static_cast<std::size_t>(y));
    }
    const Pole& getPole(int x, int y) const {
        return plansza_.at(static_cast<std::size_t>(x)).at(static_cast<std::size_t>(y));
    }

private:
    std::vector<std::vector<Pole>> plansza_;
};

class Organizm : public Cechy {
public:
    Organizm(const std::pair<int, int>& pozycja, const Cechy& cechy)
        : pozycja_(pozycja), cechy_(cechy), stan_energii_(0.5f), wiek_(0) {}

    const std::pair<int, int>& getPozycja() const { return pozycja_; }
    void setPozycja(const std::pair<int, int>& nowa_pozycja) { pozycja_ = nowa_pozycja; }
    const Cechy& getCechy() const { return cechy_; }
    float getStanEnergii() const { return stan_energii_; }
    void updateStanEnergii(float delta) { stan_energii_ = std::max(stan_energii_ + delta, 0.0f); }

    int getWiek() const { return wiek_; }
    void zwiekszWiek() { ++wiek_; }

    const std::vector<std::pair<int, int>>& getSciezka() const { return sciezka_; }
    void wyznaczDroge(const Plansza& plansza, int zasieg = 10);
    bool zrobKrok(const Plansza& plansza);

private:
    std::pair<int, int> pozycja_;
    Cechy cechy_;
    float stan_energii_;
    int wiek_;
    std::vector<std::pair<int, int>> sciezka_;
};
Organizm reproduce(const Organizm& first, const Organizm& other, const unsigned int& seed = static_cast<unsigned int>(std::time(nullptr)));

float obliczKosztRuchu(const Organizm& organizm, const Pole& pole);

class ListaOrganizmow : public std::vector<std::unique_ptr<Organizm>> {
public:
    ListaOrganizmow() : std::vector<std::unique_ptr<Organizm>>(), licznik_krokow_(0) {}
    void dodajOrganizm(std::unique_ptr<Organizm> organizm) { this->push_back(std::move(organizm)); }
    const std::vector<std::unique_ptr<Organizm>>& getListaOrganizmow() const { return *this; }

    int getLicznikKrokow() const { return licznik_krokow_; }
    void krok_symulacji(
        const Plansza& plansza,
        int co_ile_rozmnazanie = 5,
        int max_wiek = 15,
        unsigned int seed = 42);
    void rozmnozWszystkie(unsigned int seed);
    void usunPrzestarzale(int max_wiek);

private:
    int licznik_krokow_;
};

std::vector<std::pair<int, int>> losujMiejscaNaPlanszy(
    const Plansza& plansza,
    int ile,
    unsigned int seed = 42);
void PopulateOrganizm(
    ListaOrganizmow& lista,
    const Plansza& plansza,
    int ile,
    unsigned int seed = 42);
void PopulateGoals(
    Plansza& plansza,
    int ile,
    unsigned int seed = 42);

#endif /* INCLUDE_DEFINITIONS_HPP_ */