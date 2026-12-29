/**
 * @file Bitmap.cpp
 * @brief Implémentation de Bitmap.
 */
#include "Bitmap.h"
#include <stdexcept>

Bitmap::Bitmap(int width, int height)
    : width_(width), height_(height), pixels_()
{
    if (width <= 0 || height <= 0)
    {
        throw std::invalid_argument("Bitmap dimensions must be positive");
    }

    pixels_.assign(static_cast<std::size_t>(width) * height, Pixel::White);
}

int Bitmap::getWidth() const
{
    return width_;
}

int Bitmap::getHeight() const
{
    return height_;
}

bool Bitmap::contains(int x, int y) const
{
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Pixel Bitmap::getPixel(int x, int y) const
{
    return pixels_[index(x, y)];
}

void Bitmap::setPixel(int x, int y, Pixel color)
{
    pixels_[index(x, y)] = color;
}

void Bitmap::paste(const Bitmap& other, int x, int y)
{
    for (int row = 0; row < other.height_; ++row)
    {
        for (int column = 0; column < other.width_; ++column)
        {
            setPixel(x + column, y + row, other.getPixel(column, row));
        }
    }
}

std::size_t Bitmap::index(int x, int y) const
{
    if (!contains(x, y))
    {
        throw std::out_of_range("Pixel outside the bitmap");
    }

    return static_cast<std::size_t>(y) * width_ + x;
}

std::ostream& operator<<(std::ostream& stream, const Bitmap& bitmap)
{
    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        for (int x = 0; x < bitmap.getWidth(); ++x)
        {
            const Pixel color = bitmap.getPixel(x, y);
            stream << (color == Pixel::White ? '.'
                       : color == Pixel::Black ? '#' : 'o');
        }
        stream << '\n';
    }

    return stream;
}
