#pragma once

class Menu
{
public:
    void rysujGlowne(int szerokosc, int wysokosc) const;

    void rysujInstrukcje(
        int szerokosc,
        int wysokosc
    ) const;

    void rysujPauze(
        int szerokosc,
        int wysokosc
    ) const;
};
