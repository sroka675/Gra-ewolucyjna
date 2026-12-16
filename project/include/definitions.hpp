#ifndef INCLUDE_DEFINITIONS_HPP_
#define INCLUDE_DEFINITIONS_HPP_

#include<vector>
#include<utility>
#include<memory>
#include<algorithm>
#include<ctime>
#include<stdexcept>

#define ILOSC_CECH 4
#define ILOSC_TYPOW_POL 4
// 4 jest wartością przykładową

class Cechy{
public:
    Cechy() : wektor_cech_(ILOSC_CECH, 0.5f) {};
    Cechy(const Cechy&) = default;
    Cechy& operator=(const Cechy&) = default;
    const std::vector<float>& getWektorCech() const { return wektor_cech_; }
    float operator[](const int& index) const;
    void setCecha(int index, float value);
    void RestrictRange();
    void Mutate(const unsigned int& seed);
    
private:
    std::vector<float> wektor_cech_; 
    //do zrobienia: ustalić przykładowe cechy i zdefiniować wpływ
};
Cechy AverageCechy(const Cechy& first, const Cechy& second);

class Plansza;

class Organizm {
public:
    Organizm(
        const std::pair<int, int>& pozycja,
        const Cechy& cechy,
        const Plansza& plansza);
    Organizm(const Organizm&) = default;
    Organizm& operator=(const Organizm&) = delete;
    Organizm& operator=(Organizm&&) = delete;
    const std::pair<int, int>& getPozycja() const { return pozycja_; }
    const Cechy& getCechy() const { return cechy_; }
    float getStanEnergii() const { return stan_energii_; }
    const std::vector<int>& getChosenPath() const { return chosenpath_; }
    bool otrzymalNagrodeZaCelDzisiaj() const {
        return otrzymalNagrodeZaCelDzisiaj_;
    }
    void updateStanEnergii(float delta);
    void setPozycja(
        const std::pair<int, int>& nowa_pozycja,
        const Plansza& plansza);
    void setChosenPath(
        const std::vector<int>& nowa_sciezka,
        const Plansza& plansza);
    void clearChosenPath() { chosenpath_.clear(); }
    void oznaczNagrodeZaCelDzisiaj() { otrzymalNagrodeZaCelDzisiaj_ = true; }
    void resetujNagrodeZaCelDzisiaj() { otrzymalNagrodeZaCelDzisiaj_ = false; }
private:
    std::pair<int, int> pozycja_;
    Cechy cechy_;
    float stan_energii_;
    std::vector<int> chosenpath_;
    bool otrzymalNagrodeZaCelDzisiaj_;
};
Organizm reproduce(
    const Organizm& first,
    const Organizm& other,
    const Plansza& plansza,
    const unsigned int& seed = static_cast<unsigned int>(std::time(nullptr)));

class Pole{
public:
    Pole() : typ(0) {}
    explicit Pole(int typ_pola);
    //0 traktujemy jako wartość default
    const int& getTiletype() const { return typ; }
    void setTiletype(int typ_pola);
private:
    int typ;
    //do zrobienia: ustalić przykładowe pola i zdefiniować koszt
};

class Plansza {
public:
    Plansza(const int& szerokosc, const int& wysokosc);
    Plansza(
        const int& szerokosc,
        const int& wysokosc,
        const std::vector<Pole>& cele);
    const std::vector<std::vector<Pole>>& getPlansza() const { return plansza_; }
    const std::vector<Pole>& getCele() const { return cele_; }
    void setCele(const std::vector<Pole>& cele);
    std::pair<int, int> findCel() const;
    const std::vector<Pole>& getPossibleSpawns() const { return possiblespawns_; }
    void setPossibleSpawns(const std::vector<Pole>& possiblespawns);
    std::vector<std::pair<int, int>> findPossibleSpawns() const;
    bool containsPosition(const std::pair<int, int>& position) const;
    void setPoleType(const std::pair<int, int>& position, int typ_pola);
private:
    std::vector<std::vector<Pole>> plansza_;
    std::vector<Pole> cele_;
    std::vector<Pole> possiblespawns_;
};

class ListaOrganizmow {
public:
    void dodajOrganizm(std::unique_ptr<Organizm> organizm);
    void usunMartweOrganizmy();
    const std::vector<std::unique_ptr<Organizm>>& getListaOrganizmow() const {
        return lista_organizmow_;
    }
    std::size_t size() const { return lista_organizmow_.size(); }
    bool empty() const { return lista_organizmow_.empty(); }
    const std::unique_ptr<Organizm>& operator[](std::size_t index) const {
        return lista_organizmow_.at(index);
    }
    auto begin() const { return lista_organizmow_.cbegin(); }
    auto end() const { return lista_organizmow_.cend(); }
private:
    std::vector<std::unique_ptr<Organizm>> lista_organizmow_;
};

#endif /* INCLUDE_DEFINITIONS_HPP_ */