#ifndef INCLUDE_MAINWINDOW_HPP_
#define INCLUDE_MAINWINDOW_HPP_

#include "createlevels.hpp"
#include "displayresult.hpp"
#include "displaysimulation.hpp"
#include "setboard.hpp"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTimer>
#include <QWheelEvent>

#include <memory>

// Widok mapy z obsluga przesuwania (ScrollHandDrag) i zoomu kolkiem myszy
class MapGraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    explicit MapGraphicsView(QWidget* parent = nullptr);

protected:
    void wheelEvent(QWheelEvent* event) override;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void wrocDoMenu();
    void przejdzDoKreatora();
    void zapiszIGrajZKreatora();
    void uruchomSymulacje();
    void krokSymulacjiTimer();
    void przelaczPauze();
    void pokazRezultat();
    void sprobujJeszczeRaz();

private:
    void zbudujMenu();
    void zbudujKreator();
    void zbudujEkranPlanszy();
    void zbudujEkranSymulacji();
    void zbudujEkranRezultatu();
    void odswiezMape();

    QStackedWidget* stos_ekranow_;
    QTimer* timer_symulacji_;

    // Logika z Etapu 1 (zwalniana przy powrocie do menu)
    CreateLevels creator_;
    std::unique_ptr<BoardVariables> aktualny_poziom_;
    std::unique_ptr<SetBoard> set_board_;
    std::unique_ptr<DisplaySimulation> display_sim_;

    // Elementy UI kreatora
    QSpinBox* spin_szer_;
    QSpinBox* spin_wys_;
    QLineEdit* edit_nazwa_poziomu_;

    // Elementy UI symulacji
    MapGraphicsView* widok_mapy_;
    QGraphicsScene* scena_mapy_;
    QPushButton* btn_pauza_;
    QLabel* lbl_info_sym_;

    // Elementy UI rezultatu
    QLabel* lbl_wynik_;
};

#endif /* INCLUDE_MAINWINDOW_HPP_ */