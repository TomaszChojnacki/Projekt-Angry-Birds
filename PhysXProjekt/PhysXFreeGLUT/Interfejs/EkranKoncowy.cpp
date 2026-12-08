#include "EkranKoncowy.h"
#include "HUD.h"

#include <sstream>
#include <string>

namespace
{
    void panelWyniku(
        int szerokosc,
        int wysokosc,
        const std::string& tytul,
        const std::string& opis,
        const std::string& wynik,
        const std::string& sterowanie)
    {
        HUD::rozpocznij(szerokosc, wysokosc);

        HUD::prostokat(
            0.0f, 0.0f,
            static_cast<float>(szerokosc),
            static_cast<float>(wysokosc),
            0.02f, 0.05f, 0.09f, 0.77f
        );

        const float cx = szerokosc * 0.5f;
        const float cy = wysokosc * 0.5f;

        HUD::prostokat(
            cx - 310.0f,
            cy - 175.0f,
            620.0f,
            350.0f,
            0.08f, 0.15f, 0.23f, 0.98f
        );

        HUD::tekst(
            cx, cy - 105.0f,
            tytul,
            1.0f, 0.89f, 0.35f,
            true
        );

        HUD::tekst(
            cx, cy - 45.0f,
            opis,
            1.0f, 1.0f, 1.0f,
            true
        );

        HUD::tekst(
            cx, cy + 15.0f,
            wynik,
            0.78f, 1.0f, 0.70f,
            true
        );

        HUD::tekst(
            cx, cy + 105.0f,
            sterowanie,
            1.0f, 1.0f, 1.0f,
            true
        );

        HUD::zakoncz();
    }
}

void EkranKoncowy::rysujZwyciestwo(
    int szerokosc,
    int wysokosc,
    int numerPoziomu,
    int punkty) const
{
    std::ostringstream opis;
    opis << "Ukonczono poziom " << numerPoziomu;

    std::ostringstream wynik;
    wynik << "Laczny wynik: " << punkty;

    panelWyniku(
        szerokosc,
        wysokosc,
        "ZWYCIESTWO!",
        opis.str(),
        wynik.str(),
        "N - NASTEPNY POZIOM | R - POWTORZ"
    );
}

void EkranKoncowy::rysujPrzegrana(
    int szerokosc,
    int wysokosc,
    int numerPoziomu,
    int punkty) const
{
    std::ostringstream opis;
    opis << "Nie ukonczono poziomu " << numerPoziomu;

    std::ostringstream wynik;
    wynik << "Wynik przed resetem: " << punkty;

    panelWyniku(
        szerokosc,
        wysokosc,
        "PRZEGRANA",
        opis.str(),
        wynik.str(),
        "R - NOWA GRA OD POZIOMU 1"
    );
}

void EkranKoncowy::rysujKoniecGry(
    int szerokosc,
    int wysokosc,
    int punkty) const
{
    std::ostringstream wynik;
    wynik << "Wynik koncowy: " << punkty;

    panelWyniku(
        szerokosc,
        wysokosc,
        "GRATULACJE!",
        "Ukonczono wszystkie 20 poziomow.",
        wynik.str(),
        "ENTER - NOWA GRA | M - MENU"
    );
}
