#include "Menu.h"
#include "HUD.h"

#include <string>

namespace
{
    void rysujPrzycisk(
        float srodekX,
        float srodekY,
        const std::string& napis)
    {
        HUD::prostokat(
            srodekX - 185.0f,
            srodekY - 24.0f,
            370.0f,
            48.0f,
            0.12f, 0.34f, 0.48f, 0.94f
        );

        HUD::tekst(
            srodekX,
            srodekY + 6.0f,
            napis,
            1.0f, 1.0f, 1.0f,
            true
        );
    }

    void przyciemnijEkran(int szerokosc, int wysokosc)
    {
        HUD::prostokat(
            0.0f, 0.0f,
            static_cast<float>(szerokosc),
            static_cast<float>(wysokosc),
            0.02f, 0.07f, 0.12f, 0.88f
        );
    }
}

void Menu::rysujGlowne(
    int szerokosc,
    int wysokosc) const
{
    HUD::rozpocznij(szerokosc, wysokosc);

    przyciemnijEkran(szerokosc, wysokosc);

    const float cx = szerokosc * 0.5f;
    const float cy = wysokosc * 0.5f;

    HUD::tekst(
        cx, cy - 185.0f,
        "ANGRY BIRDS",
        1.0f, 0.88f, 0.35f,
        true
    );

    HUD::tekst(
        cx, cy - 145.0f,
        "Gra fizyczna - NVIDIA PhysX",
        0.75f, 0.89f, 1.0f,
        true
    );

    rysujPrzycisk(
        cx, cy - 40.0f,
        "ENTER - NOWA GRA"
    );

    rysujPrzycisk(
        cx, cy + 30.0f,
        "I - INSTRUKCJA"
    );

    rysujPrzycisk(
        cx, cy + 100.0f,
        "ESC - WYJSCIE"
    );

    HUD::tekst(
        cx,
        wysokosc - 32.0f,
        "20 poziomow | 5 ptakow na poziom",
        0.75f, 0.84f, 0.90f,
        true
    );

    HUD::zakoncz();
}

void Menu::rysujInstrukcje(
    int szerokosc,
    int wysokosc) const
{
    HUD::rozpocznij(szerokosc, wysokosc);

    przyciemnijEkran(szerokosc, wysokosc);

    const float cx = szerokosc * 0.5f;
    const float cy = wysokosc * 0.5f;

    HUD::tekst(
        cx, cy - 195.0f,
        "INSTRUKCJA GRY",
        1.0f, 0.88f, 0.35f,
        true
    );

    HUD::tekst(
        cx, cy - 130.0f,
        "1. Kliknij czerwonego ptaka w procy.",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy - 87.0f,
        "2. Przytrzymaj LPM i przeciagnij ptaka.",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy - 44.0f,
        "3. Pusc LPM, aby wystrzelic ptaka.",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy - 1.0f,
        "4. Zniszcz konstrukcje i wyeliminuj swinie.",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy + 42.0f,
        "5. Masz 5 ptakow na kazdy poziom.",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy + 100.0f,
        "1000 punktow za swinie, 500 za pozostalego ptaka.",
        0.85f, 0.95f, 0.70f,
        true
    );

    HUD::tekst(
        cx, cy + 156.0f,
        "B lub ESC - POWROT DO MENU",
        1.0f, 0.88f, 0.35f,
        true
    );

    HUD::zakoncz();
}

void Menu::rysujPauze(
    int szerokosc,
    int wysokosc) const
{
    HUD::rozpocznij(szerokosc, wysokosc);

    HUD::prostokat(
        0.0f, 0.0f,
        static_cast<float>(szerokosc),
        static_cast<float>(wysokosc),
        0.02f, 0.05f, 0.09f, 0.65f
    );

    const float cx = szerokosc * 0.5f;
    const float cy = wysokosc * 0.5f;

    HUD::prostokat(
        cx - 250.0f,
        cy - 145.0f,
        500.0f,
        290.0f,
        0.08f, 0.15f, 0.23f, 0.96f
    );

    HUD::tekst(
        cx, cy - 85.0f,
        "PAUZA",
        1.0f, 0.88f, 0.35f,
        true
    );

    HUD::tekst(
        cx, cy - 25.0f,
        "P - WZNOW GRE",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy + 25.0f,
        "R - RESTART POZIOMU",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::tekst(
        cx, cy + 75.0f,
        "M - MENU GLOWNE",
        1.0f, 1.0f, 1.0f,
        true
    );

    HUD::zakoncz();
}
