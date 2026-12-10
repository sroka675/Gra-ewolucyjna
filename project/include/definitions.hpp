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
    const std::vector<float>& getWektorCech() const { return wektor_cech_; }
    float* operator[](const int& index) { return &wektor_cech_[index]; }
    float operator[](const int& index) const { return wektor_cech_[index]; }
    void RestrictRange();
    void Mutate(const unsigned int& seed);
    
private:
    std::vector<float> wektor_cech_; 
    //do zrobienia: ustalić przykładowe cechy i zdefiniować wpływ
};
Cechy AverageCechy(const Cechy& first, const Cechy& second);

class Organizm : public Cechy{
public:
    Organizm(const std::pair<int, int>& pozycja, const Cechy& cechy) : pozycja_(pozycja), cechy_(cechy), stan_energii_(0.5f){}
    const std::pair<int, int>& getPozycja() const { return pozycja_; }
    const Cechy& getCechy() const { return cechy_; }
    float getStanEnergii() const { return stan_energii_; }
    void updateStanEnergii(float delta) { stan_energii_ = std::max(stan_energii_ + delta , 0.0f); }
    void setPozycja(const std::pair<int, int>& nowa_pozycja) { pozycja_ = nowa_pozycja; }
private:
    std::pair<int, int> pozycja_;
    Cechy cechy_;
    float stan_energii_;
};
Organizm reproduce(const Organizm& first, const Organizm& other, const unsigned int& seed = static_cast<unsigned int>(std::time(nullptr)));

class Pole{
public:
    Pole() : typ(0) {}
    //0 traktujemy jako wartość default
    const int& getTiletype() const { return typ; }
private:
    int typ;
    //do zrobienia: ustalić przykładowe pola i zdefiniować koszt
};

class Plansza : public Pole{
public:
    Plansza(const int& szerokosc, const int& wysokosc) : plansza_(wysokosc, std::vector<Pole>(szerokosc)) {}
    const std::vector<std::vector<Pole>>& getPlansza() const { return plansza_; }
private:
    std::vector<std::vector<Pole>> plansza_;
};

class ListaOrganizmow : public std::vector<std::unique_ptr<Organizm>> {
public:
    ListaOrganizmow() : std::vector<std::unique_ptr<Organizm>>() {}
    void dodajOrganizm(std::unique_ptr<Organizm> organizm) { this->push_back(std::move(organizm)); }
    const std::vector<std::unique_ptr<Organizm>>& getListaOrganizmow() const { return *this; }
    void krok_symulacji() {
        //do zrobienia:
        throw std::logic_error("brak implementacji");
        
    }
private:
    std::vector<std::unique_ptr<Organizm>> lista_organizmow_;
};

/*
float obliczKosztRuchu(const Organizm& organizm, const Pole& pole) {
    //do zrobienia:
    throw std::logic_error("brak implementacji");
}


//Pomysł:
//Dijkstra (złożoność) O(rozmiar planszy*log(rozmiar planszy))
//Można ograniczyć dla każdego przez reinterpretacje rozmiaru planszy jako plansza do której organizm może sie dostać zanim umrze (na podstawiem mintravelcost) (maxdist)
//O(maxdist*maxdist*log(maxdist*maxdist)) dla niedużych maxdist nie będzie problemem.
//Zwrot drogi

void decydujDrogę(Organizm& organizm, const Plansza& plansza) {
    //do zrobienia implementacja
    throw std::logic_error("brak implementacji");
}

void zrobRuch(Organizm& organizm, const Plansza& plansza) {
    //do zrobienia:
    throw std::logic_error("brak implementacji");
}
*/

#endif /* INCLUDE_DEFINITIONS_HPP_ */