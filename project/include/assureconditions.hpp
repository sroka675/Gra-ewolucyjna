#ifndef INCLUDE_ASSURECONDITIONS_HPP_
#define INCLUDE_ASSURECONDITIONS_HPP_

#include "definitions.hpp"

#include <cstddef>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace assureconditions {

void assureCechyIndeks(int index, int size);
void assureCechyZakres(float value);

void assureOrganizmPozycjaNieujemna(
    const std::pair<int, int>& position);
void assureOrganizmEnergiaZmiana(float energy, float delta);
void assureOrganizmPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza);
void assureOrganizmSciezka(
    const std::vector<int>& path,
    const std::pair<int, int>& current_position,
    const Plansza& plansza);
bool assureOrganizmMartwy(float energy);
bool assureOrganizmMaEnergie(float energy, float required_energy);

void assurePoleTyp(int tile_type);

void assurePlanszaWymiary(int width, int height);
bool assurePlanszaPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    int height,
    int width);
void assurePlanszaPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza);
void assurePlanszaCelNaPlanszy(
    const std::vector<std::vector<Pole>>& grid,
    const std::vector<Pole>& goals);
void assurePlanszaNieUsuwaOstatniegoCelu(
    const std::vector<std::vector<Pole>>& grid,
    const std::vector<Pole>& goals,
    const std::pair<int, int>& position,
    int new_tile_type);

void assureListaOrganizmowNieNull(const void* pointer);

void assureBoardVariablesPole(const Pole& pole);
void assureBoardVariablesCechy(const Cechy& cechy);
void assureBoardVariablesWymiary(
    const std::pair<int, int>& dimensions);
void assureBoardVariablesNazwaPliku(
    const std::filesystem::path& filename);
void assureBoardVariablesPlikZwykly(
    const std::filesystem::file_status& status);
void assureBoardVariablesLiczbaElementow(
    bool read_succeeded,
    const std::string& label,
    long long count,
    const char* expected_label);
void assureBoardVariablesOdczytPola(bool read_succeeded);
void assureBoardVariablesOdczytCech(bool read_succeeded);
void assureBoardVariablesNaglowek(
    bool read_succeeded,
    const std::string& version,
    const char* expected_version);
void assureBoardVariablesBrakDodatkowychDanych(bool has_extra_data);
void assureBoardVariablesOdczyt(bool has_io_error);

void assureStrategiaZasieg(int radius);
void assureSterownikStrategia(const void* pointer);
void assureSterownikPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza);
bool assureSterownikSciezkaMaKrok(std::size_t path_size);

void assureSymulacjaCelNaPlanszy(
    const std::pair<int, int>& goal,
    const Plansza& plansza);
void assureSymulacjaOrganizmNaPlanszy(
    const std::unique_ptr<Organizm>& organizm,
    const Plansza& plansza);
void assureSymulacjaPolaStartowe(
    bool has_organisms,
    const std::vector<std::pair<int, int>>& spawn_positions);

bool assurePathingCelWZasiegu(
    int goal_x,
    int goal_y,
    int min_x,
    int max_x,
    int min_y,
    int max_y);
bool assurePathingKosztDojscia(float cost);

} // namespace assureconditions

#endif /* INCLUDE_ASSURECONDITIONS_HPP_ */
