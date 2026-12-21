#ifndef INCLUDE_MAINWINDOW_HPP_
#define INCLUDE_MAINWINDOW_HPP_

#include "createlevels.hpp"
#include "displayresult.hpp"
#include "displaysimulation.hpp"
#include "setboard.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTimer>
#include <QWheelEvent>

#include <array>
#include <memory>

// Widok mapy z obsluga przesuwania (ScrollHandDrag) i zoomu kolkiem myszy
class MapGraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    explicit MapGraphicsView(QWidget* parent = nullptr);

protected:
    void wheelEvent(QWheelEvent* event) override;
};

// Widok edytora planszy - klikniecie lewym przyciskiem myszy maluje kafelek
class BoardEditorView : public QGraphicsView {
    Q_OBJECT
public:
    explicit BoardEditorView(QWidget* parent = nullptr);

signals:
    void kafelekKlikniety(int row, int col);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void wrocDoMenu();
    void odswiezListePoziomow();
    void wczytajWybranyPoziom();
    void usunWybranyPoziom();
    void przejdzDoKreatora();
    void zapiszIGrajZKreatora();
    void kliknietoKafelekEdytora(int row, int col);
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
    void odswiezEdytorPlanszy();
    void odswiezMape();

    QStackedWidget* stos_ekranow_;
    QTimer* timer_symulacji_;

    // Logika gry (zwalniana przy powrocie do menu)
    CreateLevels creator_;
    std::unique_ptr<BoardVariables> aktualny_poziom_;
    std::unique_ptr<SetBoard> set_board_;
    std::unique_ptr<DisplaySimulation> display_sim_;

    // Elementy UI Menu
    QListWidget* lista_poziomow_;

    // Elementy UI Kreatora
    QSpinBox* spin_szer_;
    QSpinBox* spin_wys_;
    std::array<QCheckBox*, ILOSC_TYPOW_POL> chk_spawny_;
    std::array<QCheckBox*, ILOSC_TYPOW_POL> chk_cele_;
    std::array<QDoubleSpinBox*, ILOSC_CECH> spin_cechy_start_;
    std::array<QDoubleSpinBox*, ILOSC_CECH> spin_cechy_end_;
    QLineEdit* edit_nazwa_poziomu_;

    // Elementy UI Edytora planszy
    QComboBox* combo_typ_pola_;
    BoardEditorView* widok_edytora_;
    QGraphicsScene* scena_edytora_;

    // Elementy UI Symulacji
    MapGraphicsView* widok_mapy_;
    QGraphicsScene* scena_mapy_;
    QPushButton* btn_pauza_;
    QLabel* lbl_info_sym_;

    // Elementy UI Rezultatu
    QLabel* lbl_wynik_;
};

#endif /* INCLUDE_MAINWINDOW_HPP_ */