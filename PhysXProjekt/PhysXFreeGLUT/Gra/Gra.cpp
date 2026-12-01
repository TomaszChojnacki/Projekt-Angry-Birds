
#include "Gra.h"

#include <GL/freeglut.h>

#include <iostream>

using namespace physx;

namespace
{
    const PxVec3 POZYCJA_PROCY(
        -12.0f, 2.4f, 0.0f
    );

    constexpr float ODLEGLOSC_CHWYTANIA = 0.95f;
    constexpr float MINIMALNY_NACIAG = 0.15f;

    constexpr float CZAS_MINIMALNY_STRZALU = 1.5f;
    constexpr float CZAS_MAKSYMALNY_STRZALU = 5.0f;
}

// ---------------------------------------------
// INICJALIZACJA GRY
// ---------------------------------------------

bool Gra::inicjalizuj()
{
    std::cout << "ANGRY BIRDS - ETAP 5\n";

    if (!silnikFizyki.inicjalizuj())
    {
        std::cerr << "Blad inicjalizacji PhysX.\n";
        return false;
    }

    renderer.inicjalizuj();

    menedzerPoziomow.rozpocznijOdPoczatku();
    punktacja.resetuj();

    punktyPrzedPoziomem = 0;

    return zaladujAktualnyPoziom();
}

// ---------------------------------------------
// LADOWANIE POZIOMU
// ---------------------------------------------

bool Gra::zaladujAktualnyPoziom()
{
    // Wszystkie stare wskazniki do aktorow
    // musza zostac uniewaznione przed
    // usunieciem poprzedniej sceny poziomu.
    ostatniPtak = nullptr;
    ptakiDoUsuniecia.clear();

    naciaganie = false;
    pauza = false;

    pozycjaPtaka = POZYCJA_PROCY;
    czasOdWystrzalu = 0.0f;

    const DanePoziomu dane =
        menedzerPoziomow.pobierzDanePoziomu();

    if (!silnikFizyki.zaladujPoziom(dane))
    {
        std::cerr
            << "Nie udalo sie zaladowac poziomu "
            << dane.numer
            << "\n";

        return false;
    }

    pozostalePtaki = dane.liczbaPtakow;
    naliczoneSwinie = 0;

    stanGry = StanRozgrywki::Rozgrywka;

    std::cout
        << "Rozpoczeto poziom "
        << dane.numer
        << " / "
        << MenedzerPoziomow::LICZBA_POZIOMOW
        << "\n";

    return true;
}

// ---------------------------------------------
// NOWA GRA
// ---------------------------------------------

void Gra::rozpocznijNowaGre()
{
    menedzerPoziomow.rozpocznijOdPoczatku();

    punktacja.resetuj();
    punktyPrzedPoziomem = 0;

    if (!zaladujAktualnyPoziom())
    {
        glutLeaveMainLoop();
    }
}

// ---------------------------------------------
// RESET AKTUALNEGO POZIOMU
// ---------------------------------------------

void Gra::resetujPoziom()
{
    // Przywracamy punkty sprzed tego poziomu.
    // Odrzucamy punkty zdobyte podczas
    // aktualnej, restartowanej proby.
    punktacja.ustawWynik(punktyPrzedPoziomem);

    if (!zaladujAktualnyPoziom())
    {
        glutLeaveMainLoop();
    }
}

// ---------------------------------------------
// PRZEJSCIE DO NASTEPNEGO POZIOMU
// ---------------------------------------------

void Gra::przejdzDoNastepnegoPoziomu()
{
    if (stanGry != StanRozgrywki::Zwyciestwo)
        return;

    if (!menedzerPoziomow.przejdzDoNastepnego())
        return;

    // Punkty zdobyte do tej pory
    // beda baza dla nastepnego poziomu.
    punktyPrzedPoziomem =
        punktacja.pobierzWynik();

    if (!zaladujAktualnyPoziom())
    {
        glutLeaveMainLoop();
    }
}

// ---------------------------------------------
// OBSLUGA PROCY
// ---------------------------------------------

bool Gra::czyMoznaStrzelac() const
{
    return
        stanGry == StanRozgrywki::Rozgrywka &&
        !pauza &&
        ostatniPtak == nullptr &&
        pozostalePtaki > 0;
}

void Gra::aktualizujNaciaganie(
    int x,
    int y)
{
    if (!naciaganie)
        return;

    PxVec3 pozycjaMyszy =
        renderer.pikseleNaSwiat(x, y);

    pozycjaMyszy.z = 0.0f;

    PxVec3 wektorNaciagu =
        pozycjaMyszy - POZYCJA_PROCY;

    const float dlugosc =
        wektorNaciagu.magnitude();

    if (dlugosc > MAKS_NACIAG)
    {
        wektorNaciagu =
            wektorNaciagu.getNormalized() *
            MAKS_NACIAG;
    }

    pozycjaPtaka =
        POZYCJA_PROCY + wektorNaciagu;

    glutPostRedisplay();
}

void Gra::obsluzMysz(
    int przycisk,
    int stan,
    int x,
    int y)
{
    if (przycisk != GLUT_LEFT_BUTTON)
        return;

    if (stan == GLUT_DOWN)
    {
        if (!czyMoznaStrzelac())
            return;

        const PxVec3 pozycjaMyszy =
            renderer.pikseleNaSwiat(x, y);

        const PxVec3 roznica =
            pozycjaMyszy - pozycjaPtaka;

        if (roznica.magnitude() <=
            ODLEGLOSC_CHWYTANIA)
        {
            naciaganie = true;
            aktualizujNaciaganie(x, y);
        }
    }
    else if (stan == GLUT_UP)
    {
        if (!naciaganie)
            return;

        if (pauza)
        {
            naciaganie = false;
            pozycjaPtaka = POZYCJA_PROCY;
            return;
        }

        aktualizujNaciaganie(x, y);

        naciaganie = false;
        wystrzel();
    }
}

void Gra::obsluzRuchMyszy(int x, int y)
{
    aktualizujNaciaganie(x, y);
}

void Gra::wystrzel()
{
    if (!czyMoznaStrzelac())
        return;

    const PxVec3 wektorWystrzalu =
        POZYCJA_PROCY - pozycjaPtaka;

    if (wektorWystrzalu.magnitude() <
        MINIMALNY_NACIAG)
    {
        pozycjaPtaka = POZYCJA_PROCY;
        return;
    }

    const PxVec3 predkoscPoczatkowa =
        wektorWystrzalu * SILA_WYSTRZALU;

    ostatniPtak =
        silnikFizyki.wystrzelPtaka(
            pozycjaPtaka,
            predkoscPoczatkowa
        );

    if (!ostatniPtak)
    {
        std::cerr << "Blad tworzenia ptaka.\n";
        pozycjaPtaka = POZYCJA_PROCY;
        return;
    }

    --pozostalePtaki;
    czasOdWystrzalu = 0.0f;

    std::cout
        << "Wystrzelono ptaka. Pozostalo: "
        << pozostalePtaki
        << "\n";
}

// ---------------------------------------------
// ZAKONCZENIE STRZALU
// ---------------------------------------------

void Gra::przygotujKolejnegoPtaka()
{
    if (ostatniPtak)
    {
        PtakDoUsuniecia staryPtak;

        staryPtak.aktor = ostatniPtak;
        staryPtak.pozostalyCzas =
            CZAS_ZNIKANIA_PTAKA;

        ptakiDoUsuniecia.push_back(staryPtak);
    }

    ostatniPtak = nullptr;

    pozycjaPtaka = POZYCJA_PROCY;
    czasOdWystrzalu = 0.0f;
    naciaganie = false;

    if (pozostalePtaki > 0)
    {
        std::cout << "Kolejny ptak gotowy.\n";
    }
}

// ---------------------------------------------
// USUWANIE STARYCH PTAKOW
// ---------------------------------------------

void Gra::aktualizujUsuwaniePtakow()
{
    for (auto it = ptakiDoUsuniecia.begin();
        it != ptakiDoUsuniecia.end();)
    {
        it->pozostalyCzas -= KROK_FIZYKI;

        if (it->pozostalyCzas <= 0.0f)
        {
            // Usuniecie tylko miedzy
            // krokami symulacji PhysX.
            silnikFizyki.usunPtaka(it->aktor);

            it = ptakiDoUsuniecia.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// ---------------------------------------------
// PUNKTACJA
// ---------------------------------------------

void Gra::sprawdzPunktacje()
{
    const int wyeliminowane =
        silnikFizyki.pobierzWyeliminowaneSwinie();

    const int noweEliminacje =
        wyeliminowane - naliczoneSwinie;

    if (noweEliminacje <= 0)
        return;

    punktacja.dodajPunktyZaSwinie(
        noweEliminacje
    );

    naliczoneSwinie = wyeliminowane;

    std::cout
        << "Punkty: "
        << punktacja.pobierzWynik()
        << "\n";
}

// ---------------------------------------------
// WYGRANA I PRZEGRANA
// ---------------------------------------------

void Gra::sprawdzKoniecPoziomu()
{
    if (stanGry != StanRozgrywki::Rozgrywka)
        return;

    // Warunek zwyciestwa.
    if (silnikFizyki.pobierzLiczbeSwin() == 0)
    {
        punktacja.dodajBonusZaPtaki(
            pozostalePtaki
        );

        naciaganie = false;

        if (menedzerPoziomow.czyOstatniPoziom())
        {
            stanGry = StanRozgrywki::KoniecGry;

            std::cout
                << "\nUKONCZONO WSZYSTKIE 20 POZIOMOW!\n"
                << "Wynik koncowy: "
                << punktacja.pobierzWynik()
                << "\n";
        }
        else
        {
            stanGry = StanRozgrywki::Zwyciestwo;

            std::cout
                << "\nPOZIOM UKONCZONY!\n"
                << "N - nastepny poziom\n";
        }

        return;
    }

    // Przegrana dopiero po zakonczeniu
    // lotu ostatniego ptaka.
    if (pozostalePtaki == 0 &&
        ostatniPtak == nullptr)
    {
        stanGry = StanRozgrywki::Przegrana;

        std::cout
            << "\nPRZEGRANA!\n"
            << "R - nowa gra od poziomu 1\n";
    }
}

// ---------------------------------------------
// GLOWNA AKTUALIZACJA
// ---------------------------------------------

void Gra::aktualizuj()
{
    if (!pauza &&
        stanGry == StanRozgrywki::Rozgrywka)
    {
        silnikFizyki.aktualizuj(KROK_FIZYKI);

        sprawdzPunktacje();
        sprawdzKoniecPoziomu();

        if (stanGry == StanRozgrywki::Rozgrywka &&
            ostatniPtak)
        {
            czasOdWystrzalu += KROK_FIZYKI;

            const PxVec3 predkosc =
                ostatniPtak->getLinearVelocity();

            const bool zatrzymalSie =
                ostatniPtak->isSleeping() ||
                predkosc.magnitudeSquared() < 0.25f;

            const bool minalMinimalnyCzas =
                czasOdWystrzalu >=
                CZAS_MINIMALNY_STRZALU;

            const bool minalMaksymalnyCzas =
                czasOdWystrzalu >=
                CZAS_MAKSYMALNY_STRZALU;

            if ((minalMinimalnyCzas && zatrzymalSie) ||
                minalMaksymalnyCzas)
            {
                przygotujKolejnegoPtaka();
            }
        }

        sprawdzKoniecPoziomu();
    }

    // Po zakonczeniu poziomu przekazujemy
    // aktywnego ptaka do usuniecia.
    if (stanGry != StanRozgrywki::Rozgrywka &&
        ostatniPtak != nullptr)
    {
        PtakDoUsuniecia staryPtak;
        staryPtak.aktor = ostatniPtak;
        staryPtak.pozostalyCzas =
            CZAS_ZNIKANIA_PTAKA;

        ptakiDoUsuniecia.push_back(staryPtak);

        ostatniPtak = nullptr;
    }

    if (!pauza)
    {
        aktualizujUsuwaniePtakow();
    }

    glutPostRedisplay();
}

// ---------------------------------------------
// RENDEROWANIE
// ---------------------------------------------

const char* Gra::pobierzNapisStanu() const
{
    switch (stanGry)
    {
    case StanRozgrywki::Rozgrywka:
        return "TRWA GRA";

    case StanRozgrywki::Zwyciestwo:
        return "POZIOM UKONCZONY - N: NASTEPNY";

    case StanRozgrywki::Przegrana:
        return "PRZEGRANA - R: NOWA GRA";

    case StanRozgrywki::KoniecGry:
        return "ZWYCIESTWO! UKONCZONO CALA GRE";

    default:
        return "";
    }
}

void Gra::rysuj()
{
    const bool ptakNaProcy =
        stanGry == StanRozgrywki::Rozgrywka &&
        ostatniPtak == nullptr &&
        pozostalePtaki > 0;

    renderer.rysuj(
        silnikFizyki,
        pauza,
        ptakNaProcy,
        naciaganie,
        pozycjaPtaka,
        pozostalePtaki,
        punktacja.pobierzWynik(),
        pobierzNapisStanu(),
        menedzerPoziomow.pobierzNumerPoziomu()
    );
}

void Gra::zmienRozmiarOkna(
    int szerokosc,
    int wysokosc)
{
    renderer.zmienRozmiarOkna(
        szerokosc,
        wysokosc
    );
}

// ---------------------------------------------
// KLAWIATURA
// ---------------------------------------------

void Gra::obsluzKlawisz(
    unsigned char klawisz)
{
    switch (klawisz)
    {
    case 'p':
    case 'P':
        if (stanGry == StanRozgrywki::Rozgrywka)
        {
            pauza = !pauza;

            if (pauza && naciaganie)
            {
                naciaganie = false;
                pozycjaPtaka = POZYCJA_PROCY;
            }
        }
        break;

    case 'n':
    case 'N':
        // Nastepny poziom tylko po wygranej.
        przejdzDoNastepnegoPoziomu();
        break;

    case 'r':
    case 'R':
        if (stanGry == StanRozgrywki::Przegrana ||
            stanGry == StanRozgrywki::KoniecGry)
        {
            rozpocznijNowaGre();
        }
        else
        {
            resetujPoziom();
        }
        break;

    case 27:
        glutLeaveMainLoop();
        break;
    }
}

// ---------------------------------------------
// ZAMYKANIE APLIKACJI
// ---------------------------------------------

void Gra::zakoncz()
{
    ptakiDoUsuniecia.clear();
    ostatniPtak = nullptr;

    silnikFizyki.wyczysc();
}
