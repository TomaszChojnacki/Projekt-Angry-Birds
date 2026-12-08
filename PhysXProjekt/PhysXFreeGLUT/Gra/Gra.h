#pragma once

#include "../Interfejs/HUD.h"
#include "../Interfejs/Menu.h"
#include "../Interfejs/EkranKoncowy.h"

#include "../Silnik/SilnikFizyki.h"
#include "../Silnik/Renderer.h"

#include "../Poziomy/MenedzerPoziomow.h"

#include "SystemPunktacji.h"

#include <vector>

enum class StanRozgrywki
{
    Rozgrywka,
    Zwyciestwo,
    Przegrana,
    KoniecGry
};

class Gra
{
public:
    bool inicjalizuj();

    void aktualizuj();
    void rysuj();

    void zmienRozmiarOkna(
        int szerokosc,
        int wysokosc
    );

    void obsluzKlawisz(unsigned char klawisz);

    void obsluzMysz(
        int przycisk,
        int stan,
        int x,
        int y
    );

    void obsluzRuchMyszy(int x, int y);

    void zakoncz();

private:
    SilnikFizyki silnikFizyki;
    Renderer renderer;

    SystemPunktacji punktacja;
    MenedzerPoziomow menedzerPoziomow;

    StanRozgrywki stanGry =
        StanRozgrywki::Rozgrywka;

    // Elementy interfejsu.
    HUD hud;
    Menu menu;
    EkranKoncowy ekranKoncowy;

    // Stan menu aplikacji.
    bool menuGlowne = true;
    bool pokazInstrukcje = false;

    // Aktualny rozmiar okna.
    int szerokoscOkna = 1280;
    int wysokoscOkna = 720;

    bool pauza = false;
    bool naciaganie = false;

    int pozostalePtaki = 5;
    int naliczoneSwinie = 0;

    // Wynik zdobyty przed rozpoczeciem poziomu.
    int punktyPrzedPoziomem = 0;

    physx::PxVec3 pozycjaPtaka =
        physx::PxVec3(-12.0f, 2.4f, 0.0f);

    physx::PxRigidDynamic* ostatniPtak = nullptr;

    float czasOdWystrzalu = 0.0f;

    struct PtakDoUsuniecia
    {
        physx::PxRigidDynamic* aktor = nullptr;
        float pozostalyCzas = 3.0f;
    };

    std::vector<PtakDoUsuniecia> ptakiDoUsuniecia;

    static constexpr float KROK_FIZYKI =
        1.0f / 60.0f;

    static constexpr float MAKS_NACIAG = 3.0f;

    static constexpr float SILA_WYSTRZALU = 11.0f;

    static constexpr float CZAS_ZNIKANIA_PTAKA =
        3.0f;

    bool czyMoznaStrzelac() const;

    bool zaladujAktualnyPoziom();

    void rozpocznijNowaGre();
    void resetujPoziom();
    void przejdzDoNastepnegoPoziomu();

    void aktualizujNaciaganie(int x, int y);
    void wystrzel();
    void przygotujKolejnegoPtaka();

    void aktualizujUsuwaniePtakow();

    void sprawdzPunktacje();
    void sprawdzKoniecPoziomu();

    const char* pobierzNapisStanu() const;
};
