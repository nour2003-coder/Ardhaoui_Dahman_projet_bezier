/**
 * @file Rasterizer.cpp
 * @brief Implémentation de Rasterizer.
 */
#include "Rasterizer.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

Rasterizer::Rasterizer(double scale, int margin)
    : scale_(scale), margin_(margin)
{
    if (scale <= 0.0 || margin < 0)
    {
        throw std::invalid_argument("Invalid scale or margin");
    }
}

Bitmap Rasterizer::createBitmap(const Glyph& glyph) const
{
    // Le + 1 permet de dessiner un point situé sur le bord droit ou bas.
    const int width = static_cast<int>(std::ceil(glyph.getWidth() * scale_));
    const int height = static_cast<int>(std::ceil(glyph.getHeight() * scale_));

    return Bitmap(width + 2 * margin_ + 1, height + 2 * margin_ + 1);
}

void Rasterizer::drawOutline(const Glyph& glyph, Bitmap& bitmap) const
{
    for (const Contour& contour : glyph.getContours())
    {
        const std::vector<Point> points = toPixels(contour);

        for (std::size_t i = 0; i < points.size(); ++i)
        {
            drawLine(points[i], points[(i + 1) % points.size()], bitmap);
        }
    }
}

void Rasterizer::fill(const Glyph& glyph, Bitmap& bitmap) const
{
    std::vector<std::vector<Point>> polygons;

    for (const Contour& contour : glyph.getContours())
    {
        polygons.push_back(toPixels(contour));
    }

    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        std::vector<double> crossings;

        for (const std::vector<Point>& points : polygons)
        {
            addCrossings(points, y, crossings);
        }
        std::sort(crossings.begin(), crossings.end());

        for (std::size_t i = 0; i + 1 < crossings.size(); i += 2)
        {
            const int last = static_cast<int>(std::floor(crossings[i + 1]));

            for (int x = static_cast<int>(std::ceil(crossings[i]));
                 x <= last; ++x)
            {
                bitmap.setPixel(x, y, Pixel::Black);
            }
        }
    }
}

void Rasterizer::addBorder(Bitmap& bitmap, int thickness)
{
    for (int y = 0; y < bitmap.getHeight(); ++y)
    {
        for (int x = 0; x < bitmap.getWidth(); ++x)
        {
            if (bitmap.getPixel(x, y) == Pixel::White
                && isNearBlack(bitmap, x, y, thickness))
            {
                bitmap.setPixel(x, y, Pixel::Red);
            }
        }
    }
}

std::vector<Point> Rasterizer::toPixels(const Contour& contour) const
{
    // Des points distants d’environ un demi-pixel donnent une courbe lisse.
    std::vector<Point> points = contour.flatten(0.5 / scale_);

    for (Point& point : points)
    {
        point = Point(point.x * scale_ + margin_, point.y * scale_ + margin_);
    }

    return points;
}

void Rasterizer::drawLine(const Point& start, const Point& end, Bitmap& bitmap)
{
    int x = static_cast<int>(std::lround(start.x));
    int y = static_cast<int>(std::lround(start.y));
    const int endX = static_cast<int>(std::lround(end.x));
    const int endY = static_cast<int>(std::lround(end.y));
    const int dx = std::abs(endX - x);
    const int dy = -std::abs(endY - y);
    const int stepX = x < endX ? 1 : -1;
    const int stepY = y < endY ? 1 : -1;
    int error = dx + dy;

    bitmap.setPixel(x, y, Pixel::Black);
    while (x != endX || y != endY)
    {
        const int doubled = 2 * error;

        if (doubled >= dy)
        {
            error += dy;
            x += stepX;
        }
        if (doubled <= dx)
        {
            error += dx;
            y += stepY;
        }
        bitmap.setPixel(x, y, Pixel::Black);
    }
}

void Rasterizer::addCrossings(const std::vector<Point>& points, int y,
                              std::vector<double>& crossings)
{
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const Point& a = points[i];
        const Point& b = points[(i + 1) % points.size()];

        // L’inégalité stricte d’un seul côté évite de compter deux fois un
        // sommet commun à deux segments, et ignore les segments horizontaux.
        if ((a.y <= y) != (b.y <= y))
        {
            crossings.push_back(a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y));
        }
    }
}

bool Rasterizer::isNearBlack(const Bitmap& bitmap, int x, int y, int radius)
{
    for (int dy = -radius; dy <= radius; ++dy)
    {
        for (int dx = -radius; dx <= radius; ++dx)
        {
            if (dx * dx + dy * dy <= radius * radius
                && bitmap.contains(x + dx, y + dy)
                && bitmap.getPixel(x + dx, y + dy) == Pixel::Black)
            {
                return true;
            }
        }
    }

    return false;
}
