/**
 * @file BorderedFont.cpp
 * @brief Implémentation de BorderedFont.
 */
#include "BorderedFont.h"

BorderedFont::BorderedFont(double scale, int margin)
    : FilledFont(scale, margin)
{
}

void BorderedFont::draw(const Glyph& glyph, Bitmap& bitmap) const
{
    FilledFont::draw(glyph, bitmap);
    Rasterizer::addBorder(bitmap, borderThickness_);
}
