/**
 * @file Rasterizer.h
 * @brief Conversion des glyphes en pixels.
 */
#ifndef RASTERIZER_H
#define RASTERIZER_H

#include "Bitmap.h"
#include "Glyph.h"
#include <vector>

/**
 * @brief Dessine des glyphes dans des bitmaps.
 *
 * Un point (x, y) du glyphe est placé en (x * échelle + marge,
 * y * échelle + marge). Le centre du pixel (i, j) a pour coordonnées (i, j).
 */
class Rasterizer
{
private:
    double scale_; /**< Nombre de pixels par unité de glyphe. */
    int margin_;   /**< Marge autour du glyphe, en pixels. */

public:
    /**
     * @brief Construit un rasteriseur.
     * @throws std::invalid_argument si scale <= 0 ou margin < 0.
     */
    Rasterizer(double scale, int margin);

    /** @brief Renvoie un bitmap blanc à la taille du glyphe, marges comprises. */
    Bitmap createBitmap(const Glyph& glyph) const;

    /** @brief Trace en noir tous les contours du glyphe. */
    void drawOutline(const Glyph& glyph, Bitmap& bitmap) const;

    /**
     * @brief Remplit en noir l’intérieur du glyphe, sans remplir les trous.
     *
     * Chaque ligne de pixels est coupée par les contours. D’après la règle
     * pair-impair, l’intérieur est situé entre les intersections de rang
     * impair et les suivantes.
     */
    void fill(const Glyph& glyph, Bitmap& bitmap) const;

    /**
     * @brief Colorie en rouge les pixels blancs proches d’un pixel noir.
     * @param bitmap Bitmap contenant un caractère noir.
     * @param thickness Distance maximale au caractère, en pixels.
     */
    static void addBorder(Bitmap& bitmap, int thickness);

private:
    /** @brief Renvoie la ligne brisée d’un contour, en pixels. */
    std::vector<Point> toPixels(const Contour& contour) const;

    /** @brief Trace un segment noir avec l’algorithme de Bresenham. */
    static void drawLine(const Point& start, const Point& end, Bitmap& bitmap);

    /** @brief Ajoute les abscisses où la ligne brisée fermée coupe la ligne y. */
    static void addCrossings(const std::vector<Point>& points, int y,
                             std::vector<double>& crossings);

    /** @brief Indique si un pixel noir est à une distance <= radius de (x, y). */
    static bool isNearBlack(const Bitmap& bitmap, int x, int y, int radius);
};

#endif
