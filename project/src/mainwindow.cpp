#include "../include/mainwindow.hpp"

#include <QBrush>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>

namespace {
constexpr int TILE_SIZE = 32;

QColor kolorPola(int typ) {
    switch (typ) {
        case 0: return QColor(220, 235, 210); // domyslne
        case 1: return QColor(255, 215, 0);   // cel / jedzenie
        case 2: return QColor(135, 206, 250); // spawn
        case 3: return QColor(160, 140, 120); // trudny teren
        default: return Qt::gray;
    }
}
} // namespace

MapGraphicsView::MapGraphicsView(QWidget* parent)
    : QGraphicsView(parent) {
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
}

void MapGraphicsView::wheelEvent(QWheelEvent* event) {
    constexpr double ZOOM_IN = 1.15;
    constexpr double ZOOM_OUT = 1.0 / ZOOM_IN;
    if (event->angleDelta().y() > 0) {
        scale(ZOOM_IN, ZOOM_IN);
    } else {
        scale(ZOOM_OUT, ZOOM_OUT);
    }
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      stos_ekranow_(new QStackedWidget(this)),
      timer_symulacji_(new QTimer(this)) {
    setWindowTitle("Gra Ewolucyjna");
    resize(900, 650);
    setCentralWidget(stos_ekranow_);

    connect(timer_symulacji_, &QTimer::timeout, this, &MainWindow::krokSymulacjiTimer);

    zbudujMenu();            // indeks 0
    zbudujKreator();         // indeks 1
    zbudujEkranPlanszy();    // indeks 2
    zbudujEkranSymulacji();  // indeks 3
    zbudujEkranRezultatu();  // indeks 4

    stos_ekranow_->setCurrentIndex(0);
}

void MainWindow::zbudujMenu() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    auto* tytul = new QLabel("<h2>Gra Ewolucyjna</h2>");
    tytul->setAlignment(Qt::AlignCenter);

    auto* btn_nowy = new QPushButton("Stworz nowy poziom");
    auto* btn_wyjdz = new QPushButton("Wyjdz");

    connect(btn_nowy, &QPushButton::clicked, this, &MainWindow::przejdzDoKreatora);
    connect(btn_wyjdz, &QPushButton::clicked, this, &QWidget::close);

    layout->addStretch();
    layout->addWidget(tytul);
    layout->addWidget(btn_nowy);
    layout->addWidget(btn_wyjdz);
    layout->addStretch();

    stos_ekranow_->addWidget(strona);
}

void MainWindow::zbudujKreator() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    layout->addWidget(new QLabel("<h3>Kreator poziomu</h3>"));

    spin_szer_ = new QSpinBox();
    spin_szer_->setRange(3, 50);
    spin_szer_->setValue(8);

    spin_wys_ = new QSpinBox();
    spin_wys_->setRange(3, 50);
    spin_wys_->setValue(8);

    edit_nazwa_poziomu_ = new QLineEdit("poziom1");

    layout->addWidget(new QLabel("Szerokosc planszy:"));
    layout->addWidget(spin_szer_);
    layout->addWidget(new QLabel("Wysokosc planszy:"));
    layout->addWidget(spin_wys_);
    layout->addWidget(new QLabel("Nazwa pliku poziomu (opcjonalnie do zapisu):"));
    layout->addWidget(edit_nazwa_poziomu_);

    auto* btn_graj = new QPushButton("Zapisz poziom i przejdz do planszy");
    auto* btn_menu = new QPushButton("Wroc do Menu");

    connect(btn_graj, &QPushButton::clicked, this, &MainWindow::zapiszIGrajZKreatora);
    connect(btn_menu, &QPushButton::clicked, this, &MainWindow::wrocDoMenu);

    layout->addWidget(btn_graj);
    layout->addWidget(btn_menu);
    layout->addStretch();

    stos_ekranow_->addWidget(strona);
}

void MainWindow::zbudujEkranPlanszy() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    layout->addWidget(new QLabel("<h3>Plansza gotowa do startu</h3>"));

    auto* btn_start = new QPushButton("Start symulacji");
    auto* btn_menu = new QPushButton("Wroc do Menu");

    connect(btn_start, &QPushButton::clicked, this, &MainWindow::uruchomSymulacje);
    connect(btn_menu, &QPushButton::clicked, this, &MainWindow::wrocDoMenu);

    layout->addWidget(btn_start);
    layout->addWidget(btn_menu);
    layout->addStretch();

    stos_ekranow_->addWidget(strona);
}

void MainWindow::zbudujEkranSymulacji() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    auto* pasek = new QHBoxLayout();
    btn_pauza_ = new QPushButton("Pauza");
    auto* btn_koniec = new QPushButton("Zakoncz i pokaz wynik");
    auto* btn_menu = new QPushButton("Wyjdz do Menu");
    lbl_info_sym_ = new QLabel("Organizmy: 0");

    pasek->addWidget(btn_pauza_);
    pasek->addWidget(btn_koniec);
    pasek->addWidget(btn_menu);
    pasek->addStretch();
    pasek->addWidget(lbl_info_sym_);

    scena_mapy_ = new QGraphicsScene(this);
    widok_mapy_ = new MapGraphicsView();
    widok_mapy_->setScene(scena_mapy_);

    connect(btn_pauza_, &QPushButton::clicked, this, &MainWindow::przelaczPauze);
    connect(btn_koniec, &QPushButton::clicked, this, &MainWindow::pokazRezultat);
    connect(btn_menu, &QPushButton::clicked, this, &MainWindow::wrocDoMenu);

    layout->addLayout(pasek);
    layout->addWidget(widok_mapy_);

    stos_ekranow_->addWidget(strona);
}

void MainWindow::zbudujEkranRezultatu() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    lbl_wynik_ = new QLabel("Wynik symulacji");
    lbl_wynik_->setAlignment(Qt::AlignCenter);

    auto* btn_ponownie = new QPushButton("Sprobuj jeszcze raz");
    auto* btn_menu = new QPushButton("Wroc do Menu");

    connect(btn_ponownie, &QPushButton::clicked, this, &MainWindow::sprobujJeszczeRaz);
    connect(btn_menu, &QPushButton::clicked, this, &MainWindow::wrocDoMenu);

    layout->addStretch();
    layout->addWidget(lbl_wynik_);
    layout->addWidget(btn_ponownie);
    layout->addWidget(btn_menu);
    layout->addStretch();

    stos_ekranow_->addWidget(strona);
}

void MainWindow::wrocDoMenu() {
    timer_symulacji_->stop();
    if (display_sim_) {
        display_sim_->reset();
        display_sim_.reset();
    }
    set_board_.reset();
    aktualny_poziom_.reset();
    creator_.reset();
    scena_mapy_->clear();
    stos_ekranow_->setCurrentIndex(0);
}

void MainWindow::przejdzDoKreatora() {
    creator_.reset();
    stos_ekranow_->setCurrentIndex(1);
}

void MainWindow::zapiszIGrajZKreatora() {
    try {
        creator_.ustawRozmiar(spin_szer_->value(), spin_wys_->value());
        creator_.ustawSpawnyICele({Pole(2)}, {Pole(1)});

        Cechy start;
        Cechy end;
        creator_.ustawCechyStartowe(start);
        creator_.ustawCechyKoncowe({end});

        const QString nazwa = edit_nazwa_poziomu_->text().trimmed();
        if (!nazwa.isEmpty()) {
            creator_.zapiszPoziom(nazwa.toStdString());
        }

        aktualny_poziom_ = std::make_unique<BoardVariables>(creator_.getPoziom());
        set_board_ = std::make_unique<SetBoard>(*aktualny_poziom_);
        stos_ekranow_->setCurrentIndex(2);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Blad poziomu", e.what());
    }
}

void MainWindow::uruchomSymulacje() {
    if (!set_board_) return;
    try {
        display_sim_ = std::make_unique<DisplaySimulation>(set_board_->utworzSymulacje(10));
        btn_pauza_->setText("Pauza");
        odswiezMape();
        stos_ekranow_->setCurrentIndex(3);
        timer_symulacji_->start(250); // 4 kroki na sekunde
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Blad startu", e.what());
    }
}

void MainWindow::krokSymulacjiTimer() {
    if (!display_sim_ || !display_sim_->czyAktywna()) {
        timer_symulacji_->stop();
        return;
    }
    if (display_sim_->wykonajKrokJesliAktywna()) {
        odswiezMape();
        if (display_sim_->getSymulacja().liczbaOrganizmow() == 0) {
            pokazRezultat();
        }
    }
}

void MainWindow::przelaczPauze() {
    if (!display_sim_) return;
    display_sim_->przelaczPauze();
    btn_pauza_->setText(display_sim_->czyPauza() ? "Wznow" : "Pauza");
}

void MainWindow::odswiezMape() {
    if (!display_sim_ || !display_sim_->czyAktywna()) return;

    scena_mapy_->clear();
    const auto& sym = display_sim_->getSymulacja();
    const auto& siatka = sym.getPlansza().getPlansza();

    for (std::size_t x = 0; x < siatka.size(); ++x) {
        for (std::size_t y = 0; y < siatka[x].size(); ++y) {
            auto* kafelek = scena_mapy_->addRect(
                static_cast<qreal>(y * TILE_SIZE),
                static_cast<qreal>(x * TILE_SIZE),
                TILE_SIZE,
                TILE_SIZE,
                QPen(Qt::darkGray),
                QBrush(kolorPola(siatka[x][y].getTiletype())));
            Q_UNUSED(kafelek);
        }
    }

    for (const auto& org : sym.getOrganizmy()) {
        const auto [ox, oy] = org->getPozycja();
        scena_mapy_->addEllipse(
            static_cast<qreal>(oy * TILE_SIZE + 6),
            static_cast<qreal>(ox * TILE_SIZE + 6),
            TILE_SIZE - 12,
            TILE_SIZE - 12,
            QPen(Qt::black),
            QBrush(Qt::red));
    }

    lbl_info_sym_->setText(
        QString("Organizmy: %1").arg(sym.liczbaOrganizmow()));
}

void MainWindow::pokazRezultat() {
    timer_symulacji_->stop();
    if (!display_sim_ || !aktualny_poziom_) return;

    DisplayResult result(display_sim_->getSymulacja(), *aktualny_poziom_);
    const auto& st = result.getStatystyki();
    const auto& v = st.sredni_wektor_koncowy.getWektorCech();

    QString tekst = QString(
        "<h3>%1</h3>"
        "<p>Pozostale organizmy: %2</p>"
        "<p>Srednia odleglosc od celu: %3</p>"
        "<p>Sredni wektor koncowy: [%4, %5, %6, %7]</p>")
        .arg(st.sukces ? "SUKCES!" : "PORAZKA")
        .arg(st.liczba_organizmow)
        .arg(st.srednia_odleglosc_od_celu, 0, 'f', 3)
        .arg(v[0], 0, 'f', 2)
        .arg(v[1], 0, 'f', 2)
        .arg(v[2], 0, 'f', 2)
        .arg(v[3], 0, 'f', 2);

    lbl_wynik_->setText(tekst);
    stos_ekranow_->setCurrentIndex(4);
}

void MainWindow::sprobujJeszczeRaz() {
    if (!aktualny_poziom_) {
        wrocDoMenu();
        return;
    }
    set_board_ = std::make_unique<SetBoard>(*aktualny_poziom_);
    uruchomSymulacje();
}