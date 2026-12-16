#include "../include/boardvariables.hpp"

#include "../include/assureconditions.hpp"

#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <string>
#include <system_error>

namespace {

constexpr const char* FILE_FORMAT_VERSION = "BOARD_VARIABLES_V1";
const std::filesystem::path LEVELS_DIRECTORY = "levels";

std::filesystem::path levelFilePath(
    const std::filesystem::path& filename) {

    assureconditions::assureBoardVariablesNazwaPliku(filename);
    std::filesystem::path filename_with_extension = filename;
    filename_with_extension.replace_extension(".txt");
    return LEVELS_DIRECTORY / filename_with_extension;
}

void writePoles(
    std::ofstream& output,
    const char* label,
    const std::vector<Pole>& poles) {

    output << label << ' ' << poles.size() << '\n';
    for (const Pole& pole : poles) {
        output << pole.getTiletype() << '\n';
    }
}

std::size_t readCount(std::ifstream& input, const char* expected_label) {
    std::string label;
    long long count = 0;
    const bool read_succeeded = static_cast<bool>(input >> label >> count);
    assureconditions::assureBoardVariablesLiczbaElementow(read_succeeded, label, count, expected_label);
    return static_cast<std::size_t>(count);
}

std::vector<Pole> readPoles(
    std::ifstream& input,
    const char* label) {

    const std::size_t count = readCount(input, label);
    std::vector<Pole> poles;
    poles.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        int tile_type = -1;
        const bool read_succeeded = static_cast<bool>(input >> tile_type);
        assureconditions::assureBoardVariablesOdczytPola(read_succeeded);
        Pole pole(tile_type);
        poles.push_back(pole);
    }
    return poles;
}

std::vector<Cechy> readCechy(
    std::ifstream& input,
    const char* label) {

    const std::size_t count = readCount(input, label);
    std::vector<Cechy> traits;
    traits.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        Cechy cechy;
        for (int feature_index = 0; feature_index < ILOSC_CECH; ++feature_index) {
            float value = 0.0f;
            const bool read_succeeded = static_cast<bool>(input >> value);
            assureconditions::assureBoardVariablesOdczytCech(read_succeeded);
            cechy.setCecha(feature_index, value);
        }
        traits.push_back(cechy);
    }
    return traits;
}

Cechy readSingleCechy(
    std::ifstream& input,
    const char* label) {

    const std::size_t count = readCount(input, label);
    if (count != 1U) {
        throw std::runtime_error(
            "Sekcja START_CECHY musi zawierac dokladnie jeden obiekt Cechy.");
    }

    Cechy cechy;
    for (int feature_index = 0; feature_index < ILOSC_CECH; ++feature_index) {
        float value = 0.0f;
        const bool read_succeeded = static_cast<bool>(input >> value);
        assureconditions::assureBoardVariablesOdczytCech(read_succeeded);
        cechy.setCecha(feature_index, value);
    }
    return cechy;
}

void writeCechy(
    std::ofstream& output,
    const char* label,
    const Cechy& cechy) {

    output << label << " 1\n";
    for (float value : cechy.getWektorCech()) {
        output << value << ' ';
    }
    output << '\n';
}

void writeCechy(
    std::ofstream& output,
    const char* label,
    const std::vector<Cechy>& traits) {

    output << label << ' ' << traits.size() << '\n';
    for (const Cechy& cechy : traits) {
        for (float value : cechy.getWektorCech()) {
            output << value << ' ';
        }
        output << '\n';
    }
}

} // namespace

BoardVariables::BoardVariables()
    : wielkosc_planszy_(1, 1) {}

BoardVariables::BoardVariables(
    const std::vector<Pole>& cele,
    const std::vector<Pole>& possiblespawns,
    const Cechy& startcechy,
    const std::vector<Cechy>& endcechy,
    const std::pair<int, int>& wielkosc_planszy)
    : wielkosc_planszy_(1, 1) {
    setCele(cele);
    setPossibleSpawns(possiblespawns);
    setStartCechy(startcechy);
    setEndCechy(endcechy);
    setWielkoscPlanszy(wielkosc_planszy);
}

void BoardVariables::setCele(const std::vector<Pole>& cele) {
    for (const Pole& pole : cele) {
        assureconditions::assureBoardVariablesPole(pole);
    }
    cele_ = cele;
}

void BoardVariables::setPossibleSpawns(
    const std::vector<Pole>& possiblespawns) {
    for (const Pole& pole : possiblespawns) {
        assureconditions::assureBoardVariablesPole(pole);
    }
    possiblespawns_ = possiblespawns;
}

void BoardVariables::setStartCechy(
    const Cechy& startcechy) {
    assureconditions::assureBoardVariablesCechy(startcechy);
    startcechy_ = startcechy;
}

void BoardVariables::setEndCechy(
    const std::vector<Cechy>& endcechy) {
    for (const Cechy& cechy : endcechy) {
        assureconditions::assureBoardVariablesCechy(cechy);
    }
    endcechy_ = endcechy;
}

void BoardVariables::setWielkoscPlanszy(
    const std::pair<int, int>& wielkosc_planszy) {
    assureconditions::assureBoardVariablesWymiary(wielkosc_planszy);
    wielkosc_planszy_ = wielkosc_planszy;
}

void BoardVariables::zapiszDoPliku(
    const std::filesystem::path& nazwa_pliku) const {

    const std::filesystem::path sciezka_pliku =
        levelFilePath(nazwa_pliku);

    std::error_code error;
    std::filesystem::create_directories(LEVELS_DIRECTORY, error);
    if (error) {
        throw std::filesystem::filesystem_error(
            "Nie mozna utworzyc katalogu levels.",
            LEVELS_DIRECTORY,
            error);
    }

    std::ofstream output(sciezka_pliku);
    if (!output) {
        throw std::runtime_error("Nie mozna otworzyc pliku do zapisu.");
    }

    output << FILE_FORMAT_VERSION << '\n'
           << wielkosc_planszy_.first << ' '
           << wielkosc_planszy_.second << '\n'
           << std::setprecision(std::numeric_limits<float>::max_digits10);
    writePoles(output, "CELE", cele_);
    writePoles(output, "POSSIBLE_SPAWNS", possiblespawns_);
    writeCechy(output, "START_CECHY", startcechy_);
    writeCechy(output, "END_CECHY", endcechy_);

    if (!output) {
        throw std::runtime_error("Blad podczas zapisu pliku BoardVariables.");
    }
}

BoardVariables BoardVariables::wczytajZPliku(
    const std::filesystem::path& nazwa_pliku) {

    const std::filesystem::path sciezka_pliku =
        levelFilePath(nazwa_pliku);
    std::ifstream input(sciezka_pliku);
    if (!input) {
        throw std::runtime_error("Nie mozna otworzyc pliku BoardVariables.");
    }

    std::string version;
    int width = 0;
    int height = 0;
    const bool header_read =
        static_cast<bool>(input >> version >> width >> height);
    assureconditions::assureBoardVariablesNaglowek(header_read, version, FILE_FORMAT_VERSION);
    std::vector<Pole> goals = readPoles(input, "CELE");
    std::vector<Pole> spawns = readPoles(input, "POSSIBLE_SPAWNS");
    Cechy start_traits = readSingleCechy(input, "START_CECHY");
    std::vector<Cechy> end_traits = readCechy(input, "END_CECHY");

    std::string extra_content;
    assureconditions::assureBoardVariablesBrakDodatkowychDanych(static_cast<bool>(input >> extra_content));
    assureconditions::assureBoardVariablesOdczyt(input.bad());

    return BoardVariables(
        goals,
        spawns,
        start_traits,
        end_traits,
        {width, height});
}

void BoardVariables::usunPlik(const std::filesystem::path& nazwa_pliku) {
    const std::filesystem::path sciezka_pliku =
        levelFilePath(nazwa_pliku);

    std::error_code error;
    const std::filesystem::file_status status =
        std::filesystem::symlink_status(sciezka_pliku, error);
    if (error) {
        throw std::filesystem::filesystem_error(
            "Nie mozna sprawdzic wskazanego pliku.",
            sciezka_pliku,
            error);
    }
    assureconditions::assureBoardVariablesPlikZwykly(status);

    const bool removed = std::filesystem::remove(sciezka_pliku, error);
    if (error) {
        throw std::filesystem::filesystem_error(
            "Nie mozna usunac wskazanego pliku.",
            sciezka_pliku,
            error);
    }
    if (!removed) {
        throw std::runtime_error("Nie usunieto wskazanego pliku.");
    }
}
