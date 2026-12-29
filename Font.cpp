/**
 * @file Font.cpp
 * @brief Implémentation de Font.
 */
#include "Font.h"
#include "GlyphFactory.h"
#include <stdexcept>

Font::Font(double scale, int margin)
    : rasterizer_(scale, margin)
{
}

Font::~Font()
{
}

Bitmap Font::render(char letter) const
{
    const Glyph glyph = GlyphFactory::create(letter);
    Bitmap bitmap = rasterizer_.createBitmap(glyph);

    draw(glyph, bitmap);
    return bitmap;
}

Bitmap Font::renderAlphabet(int columns) const
{
    if (columns <= 0)
    {
        throw std::invalid_argument("The number of columns must be positive");
    }

    // Tous les glyphes ont la même boîte : celle de A donne la taille d’une case.
    const int letterCount = 'Z' - 'A' + 1;
    const int rows = (letterCount + columns - 1) / columns;
    const Bitmap first = render('A');
    Bitmap sheet(columns * first.getWidth(), rows * first.getHeight());

    for (int i = 0; i < letterCount; ++i)
    {
        sheet.paste(render(static_cast<char>('A' + i)),
                    i % columns * first.getWidth(),
                    i / columns * first.getHeight());
    }

    return sheet;
}

const Rasterizer& Font::getRasterizer() const
{
    return rasterizer_;
}
