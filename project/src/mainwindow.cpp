#include "../include/mainwindow.hpp"

#include <QBrush>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>

#include <cmath>
#include <filesystem>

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

QString nazwaTypuPola(int typ) {
    switch (typ) {
        case 0: return "0 - Domyslne";
        case 1: return "1 - Cel / Jedzenie";
        case 2: return "2 - Spawn";
        case 3: return "3 - Trudny teren";
        default: return QString::number(typ);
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

BoardEditorView::BoardEditorView(QWidget* parent)
    : QGraphicsView(parent) {
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
}

void BoardEditorView::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        const QPointF pt = mapToScene(event->pos());
        const int col = static_cast<int>(std::floor(pt.x() / TILE_SIZE));
        const int row = static_cast<int>(std::floor(pt.y() / TILE_SIZE));
        emit kafelekKlikniety(row, col);
    }
    QGraphicsView::mousePressEvent(event);
}

void BoardEditorView::wheelEvent(QWheelEvent* event) {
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
    resize(950, 700);
    setCentralWidget(stos_ekranow_);

    connect(timer_symulacji_, &QTimer::timeout, this, &MainWindow::krokSymulacjiTimer);

    zbudujMenu();            // indeks 0
    zbudujKreator();         // indeks 1
    zbudujEkranPlanszy();    // indeks 2
    zbudujEkranSymulacji();  // indeks 3
    zbudujEkranRezultatu();  // indeks 4

    odswiezListePoziomow();
    stos_ekranow_->setCurrentIndex(0);
}

void MainWindow::zbudujMenu() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    auto* tytul = new QLabel("<h2>Gra Ewolucyjna</h2>");
    tytul->setAlignment(Qt::AlignCenter);

    lista_poziomow_ = new QListWidget();

    auto* pasek_poziomow = new QHBoxLayout();
    auto* btn_wczytaj = new QPushButton("Wczytaj wybrany poziom");
    auto* btn_usun = new QPushButton("Usun wybrany poziom");
    pasek_poziomow->addWidget(btn_wczytaj);
    pasek_poziomow->addWidget(btn_usun);

    auto* btn_nowy = new QPushButton("Stworz nowy poziom");
    auto* btn_wyjdz = new QPushButton("Wyjdz");

    connect(btn_wczytaj, &QPushButton::clicked, this, &MainWindow::wczytajWybranyPoziom);
    connect(btn_usun, &QPushButton::clicked, this, &MainWindow::usunWybranyPoziom);
    connect(btn_nowy, &QPushButton::clicked, this, &MainWindow::przejdzDoKreatora);
    connect(btn_wyjdz, &QPushButton::clicked, this, &QWidget::close);

    layout->addWidget(tytul);
    layout->addWidget(new QLabel("Zapisane poziomy (folder levels/):"));
    layout->addWidget(lista_poziomow_);
    layout->addLayout(pasek_poziomow);
    layout->addSpacing(12);
    layout->addWidget(btn_nowy);
    layout->addWidget(btn_wyjdz);

    stos_ekranow_->addWidget(strona);
}

void MainWindow::zbudujKreator() {
    auto* strona = new QWidget();
    auto* layout = new QVBoxLayout(strona);

    layout->addWidget(new QLabel("<h3>Kreator poziomu</h3>"));

    // 1. Rozmiar planszy
    auto* row_rozmiar = new QHBoxLayout();
    spin_szer_ = new QSpinBox();
    spin_szer_->setRange(3, 50);
    spin_szer_->setValue(6);

    spin_wys_ = new QSpinBox();
    spin_wys_->setRange(3, 50);
    spin_wys_->setValue(6);

    row_rozmiar->addWidget(new QLabel("Szerokosc:"));
    row_rozmiar->addWidget(spin_szer_);
    row_rozmiar->addWidget(new QLabel("Wysokosc:"));
    row_rozmiar->addWidget(spin_wys_);
    layout->addLayout(row_rozmiar);

    // 2. Typy pol spawn i cel
    auto* row_spawny = new QHBoxLayout();
    row_spawny->addWidget(new QLabel("Typy pol spawnu:"));
    for (int i = 0; i < ILOSC_TYPOW_POL; ++i) {
        chk_spawny_[i] = new QCheckBox(nazwaTypuPola(i));
        if (i == 2) chk_spawny_[i]->setChecked(true);
        row_spawny->addWidget(chk_spawny_[i]);
    }
    layout->addLayout(row_spawny);

    auto* row_cele = new QHBoxLayout();
    row_cele->addWidget(new QLabel("Typy pol celu:"));
    for (int i = 0; i < ILOSC_TYPOW_POL; ++i) {
        chk_cele_[i] = new QCheckBox(nazwaTypuPola(i));
        if (i == 1) chk_cele_[i]->setChecked(true);
        row_cele->addWidget(chk_cele_[i]);
    }
    layout->addLayout(row_cele);

    // 3. Wektor cech startowych
    auto* row_start = new QHBoxLayout();
    row_start->addWidget(new QLabel("Cechy startowe [0..1]:"));
    for (int i = 0; i < ILOSC_CECH; ++i) {
        spin_cechy_start_[i] = new QDoubleSpinBox();
        spin_cechy_start_[i]->setRange(0.0, 1.0);
        spin_cechy_start_[i]->setSingleStep(0.05);
        spin_cechy_start_[i]->setValue(0.5);
        row_start->addWidget(spin_cechy_start_[i]);
    }
    layout->addLayout(row_start);

    // 4. Wektor cech koncowych
    auto* row_end = new QHBoxLayout();
    row_end->addWidget(new QLabel("Cechy koncowe [0..1]:"));
    for (int i = 0; i < ILOSC_CECH; ++i) {
        spin_cechy_end_[i] = new QDoubleSpinBox();
        spin_cechy_end_[i]->setRange(0.0, 1.0);
        spin_cechy_end_[i]->setSingleStep(0.05);
        spin_cechy_end_[i]->setValue(0.5);
        row_end->addWidget(spin_cechy_end_[i]);
    }
    layout->addLayout(row_end);

    // 5. Nazwa pliku
    edit_nazwa_poziomu_ = new QLineEdit("poziom1");
    layout->addWidget(new QLabel("Nazwa pliku poziomu (zostaw puste, aby grac bez zapisu):"));
    layout->addWidget(edit_nazwa_poziomu_);

    auto* btn_graj = new QPushButton("Przejdz do edycji planszy");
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

    auto* pasek = new QHBoxLayout();
    pasek->addWidget(new QLabel("Pedzel (kliknij kafelek, aby zmienic):"));

    combo_typ_pola_ = new QComboBox();
    for (int i = 0; i < ILOSC_TYPOW_POL; ++i) {
        combo_typ_pola_->addItem(nazwaTypuPola(i), i);
    }

    auto* btn_start = new QPushButton("Start symulacji");
    auto* btn_menu = new QPushButton("Wroc do Menu");

    pasek->addWidget(combo_typ_pola_);
    pasek->addStretch();
    pasek->addWidget(btn_start);
    pasek->addWidget(btn_menu);

    scena_edytora_ = new QGraphicsScene(this);
    widok_edytora_ = new BoardEditorView();
    widok_edytora_->setScene(scena_edytora_);

    connect(widok_edytora_, &BoardEditorView::kafelekKlikniety, this, &MainWindow::kliknietoKafelekEdytora);
    connect(btn_start, &QPushButton::clicked, this, &MainWindow::uruchomSymulacje);
    connect(btn_menu, &QPushButton::clicked, this, &MainWindow::wrocDoMenu);

    layout->addLayout(pasek);
    layout->addWidget(widok_edytora_);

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

void MainWindow::odswiezListePoziomow() {
    lista_poziomow_->clear();
    const std::filesystem::path levels_dir("levels");
    if (!std::filesystem::exists(levels_dir) || !std::filesystem::is_directory(levels_dir)) {
        return;
    }
    for (const auto& entry : std::filesystem::directory_iterator(levels_dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            lista_poziomow_->addItem(
                QString::fromStdString(entry.path().stem().string()));
        }
    }
}

void MainWindow::wczytajWybranyPoziom() {
    auto* item = lista_poziomow_->currentItem();
    if (!item) {
        QMessageBox::information(this, "Brak wyboru", "Wybierz poziom z listy.");
        return;
    }
    try {
        aktualny_poziom_ = std::make_unique<BoardVariables>(
            BoardVariables::wczytajZPliku(item->text().toStdString()));
        set_board_ = std::make_unique<SetBoard>(*aktualny_poziom_);
        odswiezEdytorPlanszy();
        stos_ekranow_->setCurrentIndex(2);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Blad wczytywania", e.what());
    }
}

void MainWindow::usunWybranyPoziom() {
    auto* item = lista_poziomow_->currentItem();
    if (!item) {
        QMessageBox::information(this, "Brak wyboru", "Wybierz poziom do usuniecia.");
        return;
    }
    try {
        BoardVariables::usunPlik(item->text().toStdString());
        odswiezListePoziomow();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Blad usuwania", e.what());
    }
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
    scena_edytora_->clear();
    scena_mapy_->clear();
    odswiezListePoziomow();
    stos_ekranow_->setCurrentIndex(0);
}

void MainWindow::przejdzDoKreatora() {
    creator_.reset();
    stos_ekranow_->setCurrentIndex(1);
}

void MainWindow::zapiszIGrajZKreatora() {
    try {
        creator_.ustawRozmiar(spin_szer_->value(), spin_wys_->value());

        std::vector<Pole> spawny;
        std::vector<Pole> cele;
        for (int i = 0; i < ILOSC_TYPOW_POL; ++i) {
            if (chk_spawny_[i]->isChecked()) spawny.emplace_back(i);
            if (chk_cele_[i]->isChecked()) cele.emplace_back(i);
        }
        creator_.ustawSpawnyICele(spawny, cele);

        Cechy start;
        Cechy end;
        for (int i = 0; i < ILOSC_CECH; ++i) {
            start.setCecha(i, static_cast<float>(spin_cechy_start_[i]->value()));
            end.setCecha(i, static_cast<float>(spin_cechy_end_[i]->value()));
        }
        creator_.ustawCechyStartowe(start);
        creator_.ustawCechyKoncowe({end});

        const QString nazwa = edit_nazwa_poziomu_->text().trimmed();
        if (!nazwa.isEmpty()) {
            creator_.zapiszPoziom(nazwa.toStdString());
        }

        aktualny_poziom_ = std::make_unique<BoardVariables>(creator_.getPoziom());
        set_board_ = std::make_unique<SetBoard>(*aktualny_poziom_);
        odswiezEdytorPlanszy();
        stos_ekranow_->setCurrentIndex(2);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Blad poziomu", e.what());
    }
}

void MainWindow::odswiezEdytorPlanszy() {
    if (!set_board_) return;

    scena_edytora_->clear();
    const auto& siatka = set_board_->getPlansza().getPlansza();

    for (std::size_t x = 0; x < siatka.size(); ++x) {
        for (std::size_t y = 0; y < siatka[x].size(); ++y) {
            scena_edytora_->addRect(
                static_cast<qreal>(y * TILE_SIZE),
                static_cast<qreal>(x * TILE_SIZE),
                TILE_SIZE,
                TILE_SIZE,
                QPen(Qt::darkGray),
                QBrush(kolorPola(siatka[x][y].getTiletype())));
        }
    }
}

void MainWindow::kliknietoKafelekEdytora(int row, int col) {
    if (!set_board_) return;

    const auto& plansza = set_board_->getPlansza();
    if (!plansza.containsPosition({row, col})) {
        return;
    }

    const int nowy_typ = combo_typ_pola_->currentData().toInt();
    try {
        set_board_->ustawPole({row, col}, nowy_typ);
        odswiezEdytorPlanszy();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Nie mozna zmienic pola", e.what());
    }
}

void MainWindow::uruchomSymulacje() {
    if (!set_board_) return;
    try {
        display_sim_ = std::make_unique<DisplaySimulation>(set_board_->utworzSymulacje(10));
        btn_pauza_->setText("Pauza");
        odswiezMape();
        stos_ekranow_->setCurrentIndex(3);
        timer_symulacji_->start(250);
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
            scena_mapy_->addRect(
                static_cast<qreal>(y * TILE_SIZE),
                static_cast<qreal>(x * TILE_SIZE),
                TILE_SIZE,
                TILE_SIZE,
                QPen(Qt::darkGray),
                QBrush(kolorPola(siatka[x][y].getTiletype())));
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
    odswiezEdytorPlanszy();
    uruchomSymulacje();
}