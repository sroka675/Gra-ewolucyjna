#include "../include/assureconditions.hpp"

#include <cmath>
#include <stdexcept>

namespace {

constexpr long long MAX_SERIALIZED_ELEMENTS = 1000000;

bool containsGoalTile(
    const std::vector<std::vector<Pole>>& grid,
    const std::vector<Pole>& goals,
    const std::pair<int, int>& overridden_position,
    int overridden_tile_type) {
    for (std::size_t x = 0; x < grid.size(); ++x) {
        for (std::size_t y = 0; y < grid[x].size(); ++y) {
            const int tile_type =
                static_cast<int>(x) == overridden_position.first &&
                static_cast<int>(y) == overridden_position.second
                    ? overridden_tile_type
                    : grid[x][y].getTiletype();
            for (const Pole& goal : goals) {
                if (tile_type == goal.getTiletype()) {
                    return true;
                }
            }
        }
    }
    return false;
}

} // namespace

namespace assureconditions {

void assureCechyIndeks(int index, int size) {
    if (size < 0 || index < 0 || index >= size) {
        throw std::out_of_range("Indeks cechy znajduje sie poza zakresem.");
    }
}

void assureCechyZakres(float value) {
    if (!std::isfinite(value) || value < 0.0f || value > 1.0f) {
        throw std::invalid_argument(
            "Cecha musi byc skonczona i miescic sie w zakresie [0, 1].");
    }
}

void assureOrganizmPozycjaNieujemna(
    const std::pair<int, int>& position) {
    if (position.first < 0 || position.second < 0) {
        throw std::out_of_range("Pozycja nie moze miec ujemnych wspolrzednych.");
    }
}

void assureOrganizmEnergiaZmiana(float energy, float delta) {
    if (!std::isfinite(delta) || !std::isfinite(energy + delta)) {
        throw std::invalid_argument(
            "Zmiana energii musi prowadzic do skonczonej wartosci.");
    }
}

void assureOrganizmPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza) {
    if (!plansza.containsPosition(position)) {
        throw std::out_of_range("Nowa pozycja organizmu jest poza plansza.");
    }
}

void assureOrganizmSciezka(
    const std::vector<int>& path,
    const std::pair<int, int>& current_position,
    const Plansza& plansza) {
    if (path.size() % 2U != 0U) {
        throw std::invalid_argument(
            "Sciezka musi zawierac parzysta liczbe wspolrzednych.");
    }
    if (!path.empty() &&
        (path[0] != current_position.first ||
         path[1] != current_position.second)) {
        throw std::invalid_argument(
            "Sciezka musi rozpoczynac sie od aktualnej pozycji organizmu.");
    }
    for (std::size_t i = 0; i < path.size(); i += 2U) {
        if (!plansza.containsPosition({path[i], path[i + 1U]})) {
            throw std::out_of_range(
                "Sciezka zawiera pozycje poza plansza.");
        }
        if (i > 0U &&
            (std::abs(path[i] - path[i - 2U]) > 1 ||
             std::abs(path[i + 1U] - path[i - 1U]) > 1 ||
             (path[i] == path[i - 2U] &&
              path[i + 1U] == path[i - 1U]))) {
            throw std::invalid_argument(
                "Kolejne pola sciezki musza byc sasiadujace.");
        }
    }
}

bool assureOrganizmMartwy(float energy) {
    return energy <= 0.0f;
}

bool assureOrganizmMaEnergie(float energy, float required_energy) {
    return energy >= required_energy;
}

void assurePoleTyp(int tile_type) {
    if (tile_type < 0 || tile_type >= ILOSC_TYPOW_POL) {
        throw std::out_of_range("Nieprawidlowy typ pola na planszy.");
    }
}

void assurePlanszaWymiary(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Wymiary planszy musza byc dodatnie.");
    }
}

bool assurePlanszaPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    int height,
    int width) {
    return position.first >= 0 && position.first < height &&
           position.second >= 0 && position.second < width;
}

void assurePlanszaPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza) {
    if (!plansza.containsPosition(position)) {
        throw std::out_of_range("Pozycja pola jest poza plansza.");
    }
}

void assurePlanszaCelNaPlanszy(
    const std::vector<std::vector<Pole>>& grid,
    const std::vector<Pole>& goals) {
    if (goals.empty() ||
        !containsGoalTile(grid, goals, {-1, -1}, 0)) {
        throw std::invalid_argument(
            "Plansza musi zawierac pole odpowiadajace przynajmniej jednemu celowi.");
    }
}

void assurePlanszaNieUsuwaOstatniegoCelu(
    const std::vector<std::vector<Pole>>& grid,
    const std::vector<Pole>& goals,
    const std::pair<int, int>& position,
    int new_tile_type) {
    assurePoleTyp(new_tile_type);
    if (!goals.empty() &&
        !containsGoalTile(grid, goals, position, new_tile_type)) {
        throw std::invalid_argument(
            "Zmiana pola usunelaby ostatnie pole celu z planszy.");
    }
}

void assureListaOrganizmowNieNull(const void* pointer) {
    if (pointer == nullptr) {
        throw std::invalid_argument("Organizm nie moze byc pusty (nullptr).");
    }
}

void assureBoardVariablesPole(const Pole& pole) {
    assurePoleTyp(pole.getTiletype());
}

void assureBoardVariablesCechy(const Cechy& cechy) {
    for (float value : cechy.getWektorCech()) {
        assureCechyZakres(value);
    }
}

void assureBoardVariablesWymiary(
    const std::pair<int, int>& dimensions) {
    assurePlanszaWymiary(dimensions.first, dimensions.second);
}

void assureBoardVariablesNazwaPliku(
    const std::filesystem::path& filename) {
    if (filename.empty() ||
        filename.has_parent_path() ||
        filename.has_root_name() ||
        filename.has_root_directory() ||
        filename == "." ||
        filename == "..") {
        throw std::invalid_argument(
            "Podaj sama nazwe pliku, bez katalogu.");
    }
}

void assureBoardVariablesPlikZwykly(
    const std::filesystem::file_status& status) {
    if (status.type() != std::filesystem::file_type::regular) {
        throw std::invalid_argument(
            "Wskazana sciezka nie prowadzi do zwyklego pliku.");
    }
}

void assureBoardVariablesLiczbaElementow(
    bool read_succeeded,
    const std::string& label,
    long long count,
    const char* expected_label) {
    if (!read_succeeded ||
        label != expected_label ||
        count < 0 ||
        count > MAX_SERIALIZED_ELEMENTS) {
        throw std::runtime_error(
            "Nieprawidlowy format pliku BoardVariables.");
    }
}

void assureBoardVariablesOdczytPola(bool read_succeeded) {
    if (!read_succeeded) {
        throw std::runtime_error(
            "Niekompletna lista pol w pliku BoardVariables.");
    }
}

void assureBoardVariablesOdczytCech(bool read_succeeded) {
    if (!read_succeeded) {
        throw std::runtime_error(
            "Niekompletny wektor cech w pliku BoardVariables.");
    }
}

void assureBoardVariablesNaglowek(
    bool read_succeeded,
    const std::string& version,
    const char* expected_version) {
    if (!read_succeeded || version != expected_version) {
        throw std::runtime_error(
            "Nieprawidlowy naglowek pliku BoardVariables.");
    }
}

void assureBoardVariablesBrakDodatkowychDanych(bool has_extra_data) {
    if (has_extra_data) {
        throw std::runtime_error(
            "Dodatkowe dane na koncu pliku BoardVariables.");
    }
}

void assureBoardVariablesOdczyt(bool has_io_error) {
    if (has_io_error) {
        throw std::runtime_error(
            "Blad podczas odczytu pliku BoardVariables.");
    }
}

void assureStrategiaZasieg(int radius) {
    if (radius <= 0) {
        throw std::invalid_argument(
            "Zasieg widzenia musi byc dodatni.");
    }
}

void assureSterownikStrategia(const void* pointer) {
    if (pointer == nullptr) {
        throw std::invalid_argument(
            "Strategia ruchu nie moze byc pusta (nullptr).");
    }
}

void assureSterownikPozycjaNaPlanszy(
    const std::pair<int, int>& position,
    const Plansza& plansza) {
    if (!plansza.containsPosition(position)) {
        throw std::out_of_range(
            "Strategia wyznaczyla pozycje poza plansza.");
    }
}

bool assureSterownikSciezkaMaKrok(std::size_t path_size) {
    return path_size >= 4U;
}

void assureSymulacjaCelNaPlanszy(
    const std::pair<int, int>& goal,
    const Plansza& plansza) {
    if (!plansza.containsPosition(goal)) {
        throw std::out_of_range(
            "Cel symulacji znajduje sie poza plansza.");
    }
}

void assureSymulacjaOrganizmNaPlanszy(
    const std::unique_ptr<Organizm>& organizm,
    const Plansza& plansza) {
    assureListaOrganizmowNieNull(organizm.get());
    if (!plansza.containsPosition(organizm->getPozycja())) {
        throw std::out_of_range(
            "Pozycja organizmu jest poza plansza.");
    }
}

void assureSymulacjaPolaStartowe(
    bool has_organisms,
    const std::vector<std::pair<int, int>>& spawn_positions) {
    if (has_organisms && spawn_positions.empty()) {
        throw std::invalid_argument(
            "Plansza nie zawiera pol mozliwych miejsc startowych.");
    }
}

bool assurePathingCelWZasiegu(
    int goal_x,
    int goal_y,
    int min_x,
    int max_x,
    int min_y,
    int max_y) {
    return goal_x >= min_x && goal_x <= max_x &&
           goal_y >= min_y && goal_y <= max_y;
}

bool assurePathingKosztDojscia(float cost) {
    return std::isfinite(cost);
}

} // namespace assureconditions
