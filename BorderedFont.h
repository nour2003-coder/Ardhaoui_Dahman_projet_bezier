/**
 * @file BorderedFont.h
 * @brief Troisième police : caractère noir entouré de rouge.
 */
#ifndef BORDEREDFONT_H
#define BORDEREDFONT_H

#include "FilledFont.h"

/** @brief Police remplie, avec un contour extérieur rouge de deux pixels. */
class BorderedFont : public FilledFont
{
private:
    static const int borderThickness_ = 2; /**< Épaisseur du contour rouge. */

public:
    /** @brief Construit la police (échelle et marge en pixels). */
    BorderedFont(double scale, int margin);

protected:
    /** @brief Dessine le caractère rempli, puis l’entoure de rouge. */
    void draw(const Glyph& glyph, Bitmap& bitmap) const override;
};

#endif
