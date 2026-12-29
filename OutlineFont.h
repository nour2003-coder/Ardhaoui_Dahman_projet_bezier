/**
 * @file OutlineFont.h
 * @brief Première police : contour noir.
 */
#ifndef OUTLINEFONT_H
#define OUTLINEFONT_H

#include "Font.h"

/** @brief Police dont seul le contour est tracé, en noir. */
class OutlineFont : public Font
{
public:
    /** @brief Construit la police (échelle et marge en pixels). */
    OutlineFont(double scale, int margin);

protected:
    /** @brief Trace les contours du glyphe. */
    void draw(const Glyph& glyph, Bitmap& bitmap) const override;
};

#endif
