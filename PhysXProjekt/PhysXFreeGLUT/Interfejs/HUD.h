#pragma once

#include <string>

class HUD
{
public:
    void rysuj(
        int szerokosc,
        int wysokosc,
        int numerPoziomu,
        int ptaki,
        int swinie,
        int punkty,
        bool gpuAktywne
    ) const;

    // Wspolne funkcje rysowania interfejsu.
    static void rozpocznij(int szerokosc, int wysokosc);
    static void zakoncz();

    static void prostokat(
        float x, float y,
        float szerokosc, float wysokosc,
        float r, float g, float b, float a
    );

    static void tekst(
        float x, float y,
        const std::string& napis,
        float r = 1.0f,
        float g = 1.0f,
        float b = 1.0f,
        bool wycentruj = false
    );
};
