#ifndef INCLUDE_DISPLAYSIMULATION_HPP_
#define INCLUDE_DISPLAYSIMULATION_HPP_

#include "simulation.hpp"

#include <memory>

struct CameraState {
    float offset_x = 0.0f;
    float offset_y = 0.0f;
    float zoom = 1.0f;
};

class DisplaySimulation {
public:
    explicit DisplaySimulation(std::unique_ptr<Symulacja> symulacja);

    void przesunKamere(float dx, float dy);
    void zmienZoom(float factor);
    void ustawPauze(bool pauza) { pauza_ = pauza; }
    void przelaczPauze() { pauza_ = !pauza_; }

    bool czyPauza() const { return pauza_; }
    bool czyAktywna() const { return symulacja_ != nullptr; }
    const CameraState& getKamera() const { return kamera_; }
    const Symulacja& getSymulacja() const;

    bool wykonajKrokJesliAktywna();
    void reset();

private:
    std::unique_ptr<Symulacja> symulacja_;
    CameraState kamera_;
    bool pauza_;
};

#endif /* INCLUDE_DISPLAYSIMULATION_HPP_ */
