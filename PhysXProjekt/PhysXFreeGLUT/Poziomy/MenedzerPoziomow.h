#pragma once

#include "DanePoziomow.h"

class MenedzerPoziomow
{
public:
    static constexpr int LICZBA_POZIOMOW = 20;

    void rozpocznijOdPoczatku();

    bool ustawPoziom(int numer);
    bool przejdzDoNastepnego();

    int pobierzNumerPoziomu() const;
    bool czyOstatniPoziom() const;

    DanePoziomu pobierzDanePoziomu() const;

private:
    int aktualnyPoziom = 1;
};
