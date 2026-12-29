/**
 * @file FilledFont.cpp
 * @brief Implémentation de FilledFont.
 */
#include "FilledFont.h"

FilledFont::FilledFont(double scale, int margin)
    : Font(scale, margin)
{
}

void FilledFont::draw(const Glyph& glyph, Bitmap& bitmap) const
{
    getRasterizer().fill(glyph, bitmap);
    getRasterizer().drawOutline(glyph, bitmap);
}
