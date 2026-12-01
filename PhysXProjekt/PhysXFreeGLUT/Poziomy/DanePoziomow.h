#pragma once

#include <vector>

// Rodzaje materialow wystepujacych w poziomach.
enum class MaterialBudowlany
{
    Drewno,
    Szklo,
    Kamien
};

// Opis pojedynczego klocka.
struct DaneBloku
{
    float x = 0.0f;
    float y = 0.0f;

    float szerokosc = 1.0f;
    float wysokosc = 1.0f;

    MaterialBudowlany material =
        MaterialBudowlany::Drewno;
};

// Opis pojedynczej swini.
struct DaneSwini
{
    float x = 0.0f;
    float y = 0.6f;
};

// Wszystkie dane jednego poziomu.
struct DanePoziomu
{
    int numer = 1;
    int liczbaPtakow = 5;

    std::vector<DaneBloku> bloki;
    std::vector<DaneSwini> swinie;
};
