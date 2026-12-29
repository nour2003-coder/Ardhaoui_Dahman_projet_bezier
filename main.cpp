/**
 * @file main.cpp
 * @brief Affiche l’alphabet dans les trois polices, une fenêtre par police.
 */
#include "Application.h"
#include "BorderedFont.h"
#include "FilledFont.h"
#include "OutlineFont.h"
#include <exception>
#include <iostream>

/** @brief Point d’entrée ; renvoie 1 en cas d’erreur. */
int main()
{
    const double scale = 1.0;
    const int margin = 4;

    try
    {
        Application application;

        application.addFont("Police 1 : contour", OutlineFont(scale, margin));
        application.addFont("Police 2 : remplie", FilledFont(scale, margin));
        application.addFont("Police 3 : contour rouge",
                            BorderedFont(scale, margin));
        application.run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Erreur : " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
