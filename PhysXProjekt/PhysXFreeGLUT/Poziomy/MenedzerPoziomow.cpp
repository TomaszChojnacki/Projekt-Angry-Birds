#include "MenedzerPoziomow.h"
#include "Poziom.h"

void MenedzerPoziomow::rozpocznijOdPoczatku()
{
    aktualnyPoziom = 1;
}

bool MenedzerPoziomow::ustawPoziom(int numer)
{
    if (numer < 1 || numer > LICZBA_POZIOMOW)
        return false;

    aktualnyPoziom = numer;
    return true;
}

bool MenedzerPoziomow::przejdzDoNastepnego()
{
    if (czyOstatniPoziom())
        return false;

    ++aktualnyPoziom;
    return true;
}

int MenedzerPoziomow::pobierzNumerPoziomu() const
{
    return aktualnyPoziom;
}

bool MenedzerPoziomow::czyOstatniPoziom() const
{
    return aktualnyPoziom >= LICZBA_POZIOMOW;
}

DanePoziomu MenedzerPoziomow::pobierzDanePoziomu() const
{
    return generujDanePoziomu(aktualnyPoziom);
}
