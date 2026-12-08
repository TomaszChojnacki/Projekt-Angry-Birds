#pragma once

class EkranKoncowy
{
public:
    void rysujZwyciestwo(
        int szerokosc,
        int wysokosc,
        int numerPoziomu,
        int punkty
    ) const;

    void rysujPrzegrana(
        int szerokosc,
        int wysokosc,
        int numerPoziomu,
        int punkty
    ) const;

    void rysujKoniecGry(
        int szerokosc,
        int wysokosc,
        int punkty
    ) const;
};
