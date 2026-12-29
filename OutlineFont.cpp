/**
 * @file OutlineFont.cpp
 * @brief Implémentation de OutlineFont.
 */
#include "OutlineFont.h"

OutlineFont::OutlineFont(double scale, int margin)
    : Font(scale, margin)
{
}

void OutlineFont::draw(const Glyph& glyph, Bitmap& bitmap) const
{
    getRasterizer().drawOutline(glyph, bitmap);
}
