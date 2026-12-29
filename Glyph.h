
/**
 * @file Glyph.h
 * @brief Forme d’un caractère.
 */
#ifndef GLYPH_H
#define GLYPH_H

#include "Contour.h"
#include <vector>


/** @brief Un caractère décrit par un ensemble de contours. */
class Glyph
{
private:
    char character;
    double width;
    double height;
    std::vector<Contour> contours;

public:
    /** @brief Construit un glyphe vide dans une boîte de taille donnée. */
    Glyph(char character, double width, double height);

    /** @brief Ajoute un contour. */
    void addContour(const Contour& contour);


    /** @brief Renvoie le caractère. */
    char getCharacter() const;

    /** @brief Renvoie la largeur de la boîte. */
    double getWidth() const;


    /** @brief Renvoie la hauteur de la boîte. */
    double getHeight() const;

    /** @brief Renvoie tous les contours. */
    const std::vector<Contour>& getContours() const;
};

#endif
