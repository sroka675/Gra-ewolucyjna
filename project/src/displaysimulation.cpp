#include "../include/displaysimulation.hpp"

#include <algorithm>
#include <stdexcept>

DisplaySimulation::DisplaySimulation(std::unique_ptr<Symulacja> symulacja)
    : symulacja_(std::move(symulacja)),
      kamera_(),
      pauza_(false) {
    if (!symulacja_) {
        throw std::invalid_argument("Symulacja nie moze byc pusta (nullptr).");
    }
}

void DisplaySimulation::przesunKamere(float dx, float dy) {
    kamera_.offset_x += dx;
    kamera_.offset_y += dy;
}

void DisplaySimulation::zmienZoom(float factor) {
    if (factor <= 0.0f) {
        throw std::invalid_argument("Wspolczynnik zoomu musi byc dodatni.");
    }
    kamera_.zoom = std::clamp(kamera_.zoom * factor, 0.25f, 4.0f);
}

const Symulacja& DisplaySimulation::getSymulacja() const {
    if (!symulacja_) {
        throw std::logic_error("Brak aktywnej symulacji.");
    }
    return *symulacja_;
}

bool DisplaySimulation::wykonajKrokJesliAktywna() {
    if (!symulacja_ || pauza_) {
        return false;
    }
    symulacja_->wykonajTure();
    return true;
}

void DisplaySimulation::reset() {
    symulacja_.reset();
    kamera_ = CameraState();
    pauza_ = false;
}
