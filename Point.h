/**
 * @file Point.h
 * @brief Point 2D utilisé par tout le module géométrique.
 */
#ifndef POINT_H
#define POINT_H

/** @brief Un point en coordonnées de glyphe (x vers la droite, y vers le bas). */
struct Point
{
    double x; /**< Abscisse. */
    double y; /**< Ordonnée. */

    /** @brief Construit un point, à l’origine par défaut. */
    Point(double xCoord = 0.0, double yCoord = 0.0);

    /** @brief Renvoie le milieu du segment [a, b]. */
    static Point midpoint(const Point& a, const Point& b);

    /** @brief Renvoie le barycentre (1 - t) a + t b. */
    static Point interpolate(const Point& a, const Point& b, double t);

    /** @brief Renvoie la distance euclidienne entre a et b. */
    static double distance(const Point& a, const Point& b);
};

#endif
