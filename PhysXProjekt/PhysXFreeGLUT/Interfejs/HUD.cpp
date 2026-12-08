#include "HUD.h"

#include <GL/freeglut.h>
#include <sstream>
#include <GL/glu.h>

void HUD::rozpocznij(int szerokosc, int wysokosc)
{
    if (szerokosc < 1) szerokosc = 1;
    if (wysokosc < 1) wysokosc = 1;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(
        0.0, szerokosc,
        wysokosc, 0.0
    );

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void HUD::zakoncz()
{
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

void HUD::prostokat(
    float x, float y,
    float szerokosc, float wysokosc,
    float r, float g, float b, float a)
{
    glColor4f(r, g, b, a);

    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + szerokosc, y);
    glVertex2f(x + szerokosc, y + wysokosc);
    glVertex2f(x, y + wysokosc);
    glEnd();
}

void HUD::tekst(
    float x, float y,
    const std::string& napis,
    float r, float g, float b,
    bool wycentruj)
{
    void* czcionka = GLUT_BITMAP_HELVETICA_18;

    if (wycentruj)
    {
        int szerokoscTekstu = 0;

        for (unsigned char znak : napis)
        {
            szerokoscTekstu +=
                glutBitmapWidth(czcionka, znak);
        }

        x -= szerokoscTekstu * 0.5f;
    }

    glColor3f(r, g, b);
    glRasterPos2f(x, y);

    for (unsigned char znak : napis)
    {
        glutBitmapCharacter(czcionka, znak);
    }
}

void HUD::rysuj(
    int szerokosc,
    int wysokosc,
    int numerPoziomu,
    int ptaki,
    int swinie,
    int punkty,
    bool gpuAktywne) const
{
    rozpocznij(szerokosc, wysokosc);

    prostokat(
        0.0f, 0.0f,
        static_cast<float>(szerokosc), 84.0f,
        0.06f, 0.11f, 0.17f, 0.85f
    );

    std::ostringstream pierwszyWiersz;

    pierwszyWiersz
        << "POZIOM " << numerPoziomu << " / 20"
        << "     PTAKI: " << ptaki << " / 5"
        << "     SWINIE: " << swinie
        << "     PUNKTY: " << punkty;

    tekst(18.0f, 30.0f, pierwszyWiersz.str());

    std::ostringstream drugiWiersz;

    drugiWiersz
        << "PhysX GPU: "
        << (gpuAktywne ? "WLACZONE" : "WYLACZONE")
        << "     LPM: strzal"
        << "     P: pauza"
        << "     R: reset";

    tekst(
        18.0f, 59.0f,
        drugiWiersz.str(),
        0.75f, 0.87f, 0.95f
    );

    zakoncz();
}
