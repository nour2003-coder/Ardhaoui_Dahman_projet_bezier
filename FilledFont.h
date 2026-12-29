/**
 * @file FilledFont.h
 * @brief Deuxième police : caractère rempli en noir.
 */
#ifndef FILLEDFONT_H
#define FILLEDFONT_H

#include "Font.h"

/** @brief Police dont le contour et l’intérieur sont noirs. */
class FilledFont : public Font
{
public:
    /** @brief Construit la police (échelle et marge en pixels). */
    FilledFont(double scale, int margin);

protected:
    /** @brief Trace les contours du glyphe et remplit l’intérieur. */
    void draw(const Glyph& glyph, Bitmap& bitmap) const override;
};

#endif
