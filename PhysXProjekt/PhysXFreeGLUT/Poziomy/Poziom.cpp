#include "Poziom.h"

#include <algorithm>
#include <array>

namespace
{
    // Docelowa liczba klockow dla 20 poziomow.
    constexpr std::array<int, 20> LICZBA_BLOKOW = {
        5, 6, 8, 9, 10,
        11, 13, 15, 18, 20,
        21, 24, 28, 32, 35,
        36, 40, 44, 47, 50
    };

    // Docelowa liczba swin.
    constexpr std::array<int, 20> LICZBA_SWIN = {
        1, 1, 1, 2, 2,
        2, 2, 2, 3, 3,
        3, 3, 3, 4, 4,
        4, 4, 4, 5, 5
    };

    // Materialy pojawiaja sie stopniowo.
    MaterialBudowlany wybierzMaterial(
        int numer,
        int indeks)
    {
        if (numer <= 5)
            return MaterialBudowlany::Drewno;

        if (numer <= 10)
        {
            return indeks % 4 == 0
                ? MaterialBudowlany::Szklo
                : MaterialBudowlany::Drewno;
        }

        if (numer <= 15)
        {
            if (indeks % 7 == 0)
                return MaterialBudowlany::Kamien;

            if (indeks % 3 == 0)
                return MaterialBudowlany::Szklo;

            return MaterialBudowlany::Drewno;
        }

        if (indeks % 5 == 0)
            return MaterialBudowlany::Kamien;

        if (indeks % 3 == 0)
            return MaterialBudowlany::Szklo;

        return MaterialBudowlany::Drewno;
    }

    void dodajBlok(
        DanePoziomu& poziom,
        float x,
        float y,
        float szerokosc,
        float wysokosc,
        int indeks)
    {
        DaneBloku blok;
        blok.x = x;
        blok.y = y;
        blok.szerokosc = szerokosc;
        blok.wysokosc = wysokosc;

        blok.material = wybierzMaterial(
            poziom.numer,
            indeks
        );

        poziom.bloki.push_back(blok);
    }

    // Jedno pietro konstrukcji:
    // dwie pionowe podpory oraz gorna belka.
    void dodajPietro(
        DanePoziomu& poziom,
        float srodekX,
        int pietro)
    {
        const float wysokoscPietra = 2.2f;
        const float dol =
            pietro * wysokoscPietra;

        const float wysokoscPodpory = 1.8f;
        const float szerokoscPodpory = 0.5f;

        // Dolna krawedz podpory opiera sie
        // na ziemi albo poprzedniej belce.
        const float yPodpory =
            dol + wysokoscPodpory * 0.5f;

        int indeks = static_cast<int>(
            poziom.bloki.size()
            );

        dodajBlok(
            poziom,
            srodekX - 1.2f,
            yPodpory,
            szerokoscPodpory,
            wysokoscPodpory,
            indeks
        );

        indeks = static_cast<int>(
            poziom.bloki.size()
            );

        dodajBlok(
            poziom,
            srodekX + 1.2f,
            yPodpory,
            szerokoscPodpory,
            wysokoscPodpory,
            indeks
        );

        // Belka spoczywa bezposrednio
        // na gornej powierzchni podpor.
        indeks = static_cast<int>(
            poziom.bloki.size()
            );

        dodajBlok(
            poziom,
            srodekX,
            dol + 2.0f,
            3.2f,
            0.4f,
            indeks
        );
    }
}

DanePoziomu generujDanePoziomu(int numer)
{

    if (numer < 1)
    {
        numer = 1;
    }
    else if (numer > 20)
    {
        numer = 20;
    }


    DanePoziomu poziom;
    poziom.numer = numer;
    poziom.liczbaPtakow = 5;

    const int indeksPoziomu = numer - 1;

    const int celBlokow =
        LICZBA_BLOKOW[indeksPoziomu];

    const int celSwin =
        LICZBA_SWIN[indeksPoziomu];

    int liczbaWiezy = 1;

    if (numer >= 6)
        liczbaWiezy = 2;

    if (numer >= 11)
        liczbaWiezy = 3;

    const float srodkiWiezy[3] = {
        6.0f,
        10.0f,
        14.0f
    };

    // Wyznaczamy liczbe pelnych pieter,
    // ktore zmieszcza sie w limicie blokow.
    const int liczbaPieter = std::min(
        5,
        celBlokow / (3 * liczbaWiezy)
    );

    for (int p = 0; p < liczbaPieter; ++p)
    {
        for (int w = 0; w < liczbaWiezy; ++w)
        {
            dodajPietro(
                poziom,
                srodkiWiezy[w],
                p
            );
        }
    }

    // Pozostale bloki ustawiamy w dwoch
    // dodatkowych, niskich stosach.
    int dodatkowy = 0;

    while (static_cast<int>(poziom.bloki.size())
        < celBlokow)
    {
        const bool lewaStrona =
            dodatkowy % 2 == 0;

        const int wysokoscStosu =
            dodatkowy / 2;

        const float x =
            lewaStrona ? 2.5f : 16.0f;

        const float y =
            0.3f + wysokoscStosu * 0.6f;

        dodajBlok(
            poziom,
            x,
            y,
            0.65f,
            0.6f,
            static_cast<int>(poziom.bloki.size())
        );

        ++dodatkowy;
    }

    // Pierwsze swinie znajduja sie
    // na ziemi, w srodku konstrukcji.
    for (int i = 0;
        i < std::min(celSwin, liczbaWiezy);
        ++i)
    {
        DaneSwini swinia;
        swinia.x = srodkiWiezy[i];
        swinia.y = 0.6f;

        poziom.swinie.push_back(swinia);
    }

    // Pozostale swinie umieszczamy
    // na belkach pierwszego pietra.
    int dodatkoweSwinie =
        celSwin - liczbaWiezy;

    for (int i = 0; i < dodatkoweSwinie; ++i)
    {
        DaneSwini swinia;
        swinia.x = srodkiWiezy[
            i % liczbaWiezy
        ];

        // Belka pierwszego pietra konczy
        // sie na y = 2.2. Promien swini 0.6.
        swinia.y = 2.8f;

        poziom.swinie.push_back(swinia);
    }

    return poziom;
}
