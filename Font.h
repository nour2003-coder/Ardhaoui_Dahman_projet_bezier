/**
 * @file Font.h
 * @brief Classe de base des polices de caractères.
 */
#ifndef FONT_H
#define FONT_H

#include "Bitmap.h"
#include "Glyph.h"
#include "Rasterizer.h"

/**
 * @brief Police abstraite pour les lettres majuscules de A à Z.
 *
 * Les classes filles choisissent le style en définissant draw().
 */
class Font
{
private:
    Rasterizer rasterizer_;

public: // structors
    /** @brief Construit une police (échelle et marge en pixels). */
    Font(double scale, int margin);

    /** @brief Destructeur virtuel, la classe étant une base polymorphe. */
    virtual ~Font();

public:
    /**
     * @brief Dessine une lettre dans un nouveau bitmap.
     * @throws std::invalid_argument si letter n’est pas entre A et Z.
     */
    Bitmap render(char letter) const;

    /**
     * @brief Dessine tout l’alphabet dans une grille.
     * @param columns Nombre de lettres par ligne.
     * @throws std::invalid_argument si columns n’est pas positif.
     */
    Bitmap renderAlphabet(int columns) const;

protected:
    /** @brief Renvoie le rasteriseur utilisé par les classes filles. */
    const Rasterizer& getRasterizer() const;

    /** @brief Dessine le glyphe dans le style de la police. */
    virtual void draw(const Glyph& glyph, Bitmap& bitmap) const = 0;
};

#endif
