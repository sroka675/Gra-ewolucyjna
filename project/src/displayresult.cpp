#include "../include/displayresult.hpp"

#include <cmath>
#include <limits>

DisplayResult::DisplayResult(
    const Symulacja& symulacja,
    const BoardVariables& board_variables) {
    const auto& organizmy = symulacja.getOrganizmy();
    const auto& cele = board_variables.getEndCechy();

    statystyki_.sukces = symulacja.czyCechyWszystkichOrganizmowBliskieCelowi();
    statystyki_.liczba_organizmow = organizmy.size();

    if (organizmy.empty()) {
        statystyki_.srednia_odleglosc_od_celu = 0.0f;
        return;
    }

    // Wyliczenie średniego wektora cech końcowych populacji
    for (int i = 0; i < ILOSC_CECH; ++i) {
        float suma = 0.0f;
        for (const auto& org : organizmy) {
            suma += org->getCechy()[i];
        }
        statystyki_.sredni_wektor_koncowy.setCecha(
            i,
            suma / static_cast<float>(organizmy.size()));
    }

    // Wyliczenie średniej minimalnej odległości euklidesowej od wektorów docelowych
    if (!cele.empty()) {
        float suma_odleglosci = 0.0f;
        for (const auto& org : organizmy) {
            float min_dystans = std::numeric_limits<float>::infinity();
            const auto& cechy_org = org->getCechy().getWektorCech();

            for (const Cechy& cel : cele) {
                const auto& cechy_celu = cel.getWektorCech();
                float suma_kwadratow = 0.0f;
                for (std::size_t i = 0; i < cechy_org.size(); ++i) {
                    const float diff = cechy_org[i] - cechy_celu[i];
                    suma_kwadratow += diff * diff;
                }
                const float dystans = std::sqrt(suma_kwadratow);
                if (dystans < min_dystans) {
                    min_dystans = dystans;
                }
            }
            suma_odleglosci += min_dystans;
        }
        statystyki_.srednia_odleglosc_od_celu =
            suma_odleglosci / static_cast<float>(organizmy.size());
    }
}